// Build-time diagrams: ```d2 and ```packet blocks in content/**/*.md become inline SVG before the pages
// reach the browser, so readers download finished drawings and nothing is laid out client-side.
import { createHash } from 'node:crypto';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { availableParallelism } from 'node:os';
import { fileURLToPath } from 'node:url';
import { D2 } from '@terrastruct/d2';
import type { Plugin } from 'vite';

// D2's recursive glob `**` also matches inside `vars` and breaks the theme, so the defaults are applied with
// fixed-depth globs: three levels of nesting are more than any diagram here uses.
function globs() {
  const depths = ['', '*.', '*.*.'];
  const shapes = ['border-radius: 12', 'stroke: "#d2d2d7"', 'fill: "#ffffff"', 'font-color: "#1d1d1f"'];
  const edges = ['->', '<->', '--'];
  return [
    ...depths.flatMap((d) => shapes.map((s) => `${d}*.style.${s}`)),
    ...depths.flatMap((d) => edges.flatMap((e) => [`${d}(* ${e} *)[*].style.stroke: "#a1a1a6"`, `${d}(* ${e} *)[*].style.font-color: "#6e6e73"`])),
  ].join('\n');
}

/** Shared look: white cards with hairlines, grey connectors; `class: accent | soft | group | muted | blank` per node. */
const PRELUDE = `
vars: {
  d2-config: {
    layout-engine: dagre
    theme-overrides: {
      N1: "#1d1d1f"; N2: "#6e6e73"; N3: "#86868b"; N4: "#d2d2d7"; N5: "#e8e8ed"; N6: "#f5f5f7"; N7: "#ffffff"
      B1: "#d2d2d7"; B2: "#a1a1a6"; B3: "#d2d2d7"; B4: "#f5f5f7"; B5: "#ffffff"; B6: "#ffffff"
      AA2: "#3949ab"; AA4: "#e8ebf7"; AA5: "#f4f6fc"; AB4: "#f5f5f7"; AB5: "#f5f5f7"
    }
  }
}
${globs()}
`;

// The prelude's globs win over D2 `classes`, so `class: …` is rewritten as an explicit style,
// which does take precedence over globs.
const CLASS_STYLES: Record<string, string> = {
  accent: 'stroke: "#3949ab"; stroke-width: 2; font-color: "#303f9f"; fill: "#f8f9fe"',
  group: 'fill: "#f5f5f7"; stroke: "#f5f5f7"; border-radius: 20; font-color: "#86868b"; font-size: 15; bold: false',
  muted: 'font-color: "#a1a1a6"; stroke: "#e8e8ed"; stroke-dash: 3',
  // A second, softer highlight (e.g. control frames next to data frames in a timeline).
  soft: 'stroke: "#a8b9cc"; fill: "#f1f5f9"; font-color: "#44586f"',
  // An invisible cell, to leave holes in grid diagrams.
  blank: 'fill: transparent; stroke: transparent; font-color: transparent',
};
export const inlineClasses = (source: string) =>
  source.replace(/(^|[\s{;])((?:[\w-]+\.)*)class:\s*(accent|group|muted|soft|blank)\b/g, (_, pre: string, path: string, name: string) => `${pre}${path}style: { ${CLASS_STYLES[name]} }`);

/**
 * An RFC-style header diagram. One field per line: `0-15 Source Port`, `64- data` (open-ended), an optional `*` at
 * the end highlights the field; an optional first line `bits 16` sets the row width (default 32).
 */
export function packet(spec: string) {
  const lines = spec.split('\n').map((l) => l.trim()).filter(Boolean);
  let width = 32;
  if (/^bits\s+\d+$/.test(lines[0] ?? '')) width = Number(lines.shift()!.split(/\s+/)[1]);
  type Field = { from: number; to: number; label: string; accent: boolean; open: boolean };
  const fields: Field[] = lines.map((l) => {
    const m = l.match(/^(\d+)-(\d*)\s+(.+?)(\s*\*)?$/);
    if (!m) throw new Error(`packet: cannot parse "${l}"`);
    const from = Number(m[1]);
    const open = m[2] === '';
    const to = open ? Math.ceil((from + 1) / width) * width - 1 : Number(m[2]);
    return { from, to, label: m[3], accent: !!m[4], open };
  });
  const bitW = width === 32 ? 22 : 40, rowH = 46, top = 28, left = 1;
  const rows = Math.ceil((Math.max(...fields.map((f) => f.to)) + 1) / width);
  const W = width * bitW + 2, H = top + rows * rowH + 2;
  const esc = (s: string) => s.replace(/&/g, '&amp;').replace(/</g, '&lt;');
  const out: string[] = [];
  // Bit numbers above the first row, every bit for 16-bit rows, every 8 (and 31) for 32-bit rows.
  for (let b = 0; b < width; b++) {
    if (width === 32 && b % 8 !== 0 && b !== 31 && b % 8 !== 7) continue;
    out.push(`<text x="${left + b * bitW + bitW / 2}" y="${top - 10}" class="pk-bit">${b}</text>`);
  }
  for (const f of fields) {
    // A field may span rows: draw one box per row segment, the label in the widest one.
    const segs: [number, number][] = [];
    for (let s = f.from; s <= f.to; s = (Math.floor(s / width) + 1) * width) segs.push([s, Math.min(f.to, (Math.floor(s / width) + 1) * width - 1)]);
    const widest = segs.reduce((a, b) => (b[1] - b[0] > a[1] - a[0] ? b : a));
    for (const [a, b] of segs) {
      const x = left + (a % width) * bitW, y = top + Math.floor(a / width) * rowH, w = (b - a + 1) * bitW;
      out.push(`<rect x="${x}" y="${y}" width="${w}" height="${rowH}" class="pk-field${f.accent ? ' pk-accent' : ''}${f.open ? ' pk-open' : ''}"/>`);
      if (a === widest[0]) out.push(`<text x="${x + w / 2}" y="${y + rowH / 2 + 5}" class="pk-label${f.accent ? ' pk-accent' : ''}">${esc(f.label)}</text>`);
      // The other pieces of a field that wraps rows say which field they continue (name only, no value).
      else out.push(`<text x="${x + w / 2}" y="${y + rowH / 2 + 4}" class="pk-cont">↳ ${esc(f.label.split(' = ')[0])}</text>`);
    }
  }
  return `<svg class="packet" viewBox="0 0 ${W} ${H}" width="${W}" height="${H}" role="img" aria-label="${esc(fields.map((f) => f.label).join(', '))}">${out.join('')}</svg>`;
}

// Rendering every diagram takes tens of seconds, and the dev server would repeat it at each start while the page
// stays blank. Finished SVGs are kept on disk, keyed by a hash of everything that shapes them.
const CACHE_DIR = fileURLToPath(new URL('./node_modules/.cache/so-diagrams/', import.meta.url));
const D2_VERSION = readFile(new URL('./node_modules/@terrastruct/d2/package.json', import.meta.url), 'utf8')
  .then((p) => (JSON.parse(p) as { version: string }).version)
  .catch(() => 'unknown');

// A few D2 workers; each handles one request at a time, so the calls given to a worker are chained.
const workers = Array.from({ length: Math.max(1, Math.min(4, availableParallelism() - 1)) }, () => ({
  d2: undefined as D2 | undefined,
  queue: Promise.resolve() as Promise<unknown>,
}));
let nextWorker = 0;
const cache = new Map<string, string>();
async function renderD2(source: string, salt: string): Promise<string> {
  const full = PRELUDE + inlineClasses(source);
  const key = createHash('sha256').update(`${await D2_VERSION}\0${salt}\0${full}`).digest('hex');
  const hit = cache.get(key) ?? (await readFile(CACHE_DIR + key + '.svg', 'utf8').catch(() => undefined));
  if (hit) return hit;
  const w = workers[nextWorker++ % workers.length];
  const job = w.queue.then(async () => {
    const d2 = (w.d2 ??= new D2());
    const result = await d2.compile(full).catch((e: unknown) => {
      // D2 reports "index:LINE:COL: message"; show the offending line too, without the prelude offset.
      let msg = String((e as Error).message ?? e);
      try {
        msg = (JSON.parse(msg) as { errmsg: string }[]).map((x) => x.errmsg).join('; ');
      } catch {
        // not D2's JSON error list: keep the raw message
      }
      const at = Number(msg.match(/index:(\d+):/)?.[1] ?? 0);
      const line = full.split('\n')[at - 1] ?? '';
      throw new Error(`${msg} — line ${at - PRELUDE.split('\n').length + 1}: ${line.trim()}`);
    });
    const svg = await d2.render(result.diagram, { ...result.renderOptions, pad: 12, noXMLTag: true, salt, scale: 1 });
    cache.set(key, svg);
    await mkdir(CACHE_DIR, { recursive: true });
    await writeFile(CACHE_DIR + key + '.svg', svg);
    return svg;
  });
  w.queue = job.catch(() => undefined);
  return job;
}

/** Replace every diagram block of a page with `<div class="diagram">…svg…</div>`, kept on one line for Markdown. */
export async function renderDiagrams(markdown: string, file: string) {
  const blocks = /^([ \t]*)```(d2|packet)[^\n]*\n([\s\S]*?)\n\1```[ \t]*$/gm;
  const found = [...markdown.matchAll(blocks)];
  // All the diagrams of the page at once, spread over the workers.
  const svgs = await Promise.all(
    found.map(async ([, indent, kind, body], n) => {
      const source = body.replace(new RegExp(`^${indent}`, 'gm'), '');
      try {
        return kind === 'packet' ? packet(source) : await renderD2(source, `${file.replace(/\W/g, '-')}-${n}`);
      } catch (e) {
        throw new Error(`${file}: ${kind} diagram #${n + 1}: ${(e as Error).message}`);
      }
    }),
  );
  let out = markdown;
  for (const [n, [whole, indent, kind]] of found.entries()) {
    const svg = svgs[n];
    // Wide diagrams shrink only to a fraction of their natural width --w (docs.css: 80%, 62% on phones); beyond that the
    // frame scrolls, so labels stay readable.
    const natural = Number(svg.match(/<svg[^>]*?\swidth="(\d+(?:\.\d+)?)"/)?.[1] ?? 0);
    // The diagram frame is ~760 px wide: a diagram that cannot shrink to fit (80% of its width at most) scrolls sideways.
    if (natural * 0.8 > 760) console.warn(`${file}: ${kind} diagram #${n + 1} is ${Math.round(natural)} px wide and will scroll; use direction: down or shorter labels`);
    const sized = natural ? svg.replace('<svg', `<svg style="--w:${Math.round(natural)}px"`) : svg;
    const html = `${indent}<div class="diagram${kind === 'packet' ? ' diagram-packet' : ''}">${sized.replace(/\s*\n\s*/g, ' ')}</div>`;
    out = out.replace(whole, () => html); // a function: `$` in the SVG must not be read as a replacement pattern
  }
  return out;
}

export function diagrams(): Plugin {
  return {
    name: 'so-diagrams',
    enforce: 'pre',
    async load(id) {
      const [file, query] = id.split('?');
      if (query !== 'raw' || !file.endsWith('.md') || !file.includes('/content/')) return;
      this.addWatchFile(file);
      return `export default ${JSON.stringify(await renderDiagrams(await readFile(file, 'utf8'), file.slice(file.indexOf('/content/') + 9)))}`;
    },
    closeBundle() {
      // The WASM workers would keep Node alive after the build.
      for (const w of workers) {
        (w.d2 as unknown as { worker?: { terminate(): void } } | undefined)?.worker?.terminate();
        w.d2 = undefined;
      }
    },
  };
}
