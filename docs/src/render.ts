// Markdown → HTML for the pages in content/, at build time (src/site.ts writes one file per page; nothing here runs
// in the browser). The dialect is the MkDocs Material subset the pages use: admonitions, tabs, $…$ math, ```d2 and
// ```packet diagrams (drawn by diagrams.ts while the files load) and `--8<--` lines that include real sources.
import katex from 'katex';
import { Marked, Renderer, type Tokens } from 'marked';
import { esc, highlight } from './highlight';

const raw = import.meta.glob(['../content/**/*.md', '!../content/**/_*.md'], { query: '?raw', import: 'default', eager: true }) as Record<string, string>;
// The same files without the diagram pass (diagrams.ts only handles `?raw`): d2 sources read well as text.
const plainRaw = import.meta.glob(['../content/**/*.md', '!../content/**/_*.md'], { query: '?raw&source', import: 'default', eager: true }) as Record<string, string>;
// Sources a page can include with a `--8<-- "labs/x/y.c"` line, so the code shown is always the real one.
const sources = import.meta.glob(
  ['../../lib/*.{c,h}', '../../tools/*.c', '../../labs/**/*.{c,h}'],
  { query: '?raw', import: 'default', eager: true },
) as Record<string, string>;
const strip = (k: string) => k.slice('../content/'.length);
export const pages = new Map(Object.entries(raw).map(([k, v]) => [strip(k), v]));
export const sourcePages = new Map(Object.entries(plainRaw).map(([k, v]) => [strip(k), v]));

/* ---------- Routes: content/corso/1-1.md is served at docs/corso/1-1/, content/corso/index.md at docs/corso/ ---------- */
export const routeOf = (file: string) => file.replace(/(^|\/)index\.md$/, '').replace(/\.md$/, '');
/** From the page of `route` back to the docs root, relative, so the site works under any path (`''` at the root). */
export const up = (route: string) => '../'.repeat(route ? route.split('/').length : 0);
/** A link to the page of `route`, from a page whose way back to the docs root is `base`. */
export const href = (base: string, route: string, hash = '') => (base + (route ? `${route}/` : '') || './') + hash;
/** Resolve a link written in `from` (relative, as in any Markdown editor) to a content file path. */
const resolve = (from: string, ref: string) => new URL(ref, `https://docs/${from}`).pathname.slice(1);

// Same rule as Python-Markdown's toc extension, so #anchors written by hand keep working.
export const slug = (s: string) =>
  s.normalize('NFKD').replace(/[̀-ͯ]/g, '').replace(/[^\w\s-]/g, '').trim().toLowerCase().replace(/[-\s]+/g, '-');
const text = (html: string) =>
  html.replace(/<[^>]+>/g, '').replace(/&(amp|lt|gt|quot|#39);/g, (_, e: string) => ({ amp: '&', lt: '<', gt: '>', quot: '"', '#39': "'" })[e]!);

/* ---------- Sidebar order from SUMMARY.md ---------- */
interface Entry {
  title: string;
  file?: string;
  children: Entry[];
}
function entries(list: Tokens.List): Entry[] {
  return list.items.map((item) => {
    const t = item.tokens.find((x) => x.type === 'text') as Tokens.Text | undefined;
    const link = t?.tokens?.find((x) => x.type === 'link') as Tokens.Link | undefined;
    const sub = item.tokens.find((x) => x.type === 'list') as Tokens.List | undefined;
    return { title: link?.text ?? t?.text.trim() ?? '', file: link && resolve('SUMMARY.md', link.href), children: sub ? entries(sub) : [] };
  });
}
const summary = new Marked().lexer(pages.get('SUMMARY.md') ?? '').find((t) => t.type === 'list') as Tokens.List | undefined;
const tree = summary ? entries(summary) : [{ title: 'Home', file: 'index.md', children: [] }];
/** Every page in reading order, with the titles of the groups above it. */
export const order: { file: string; title: string; trail: string[] }[] = [];
(function walk(list: Entry[], trail: string[]) {
  for (const e of list) {
    if (e.file) order.push({ file: e.file, title: e.title, trail });
    walk(e.children, e.file ? trail : [...trail, e.title]);
  }
})(tree, []);

/** The sidebar for the page `active`, its groups open down to it. */
export function navHtml(active: string, base: string) {
  const list = (items: Entry[], depth: number): [string, boolean] => {
    let any = false;
    const html = items
      .map((e) => {
        const on = e.file === active;
        const link = e.file && `<a class="nav-link${on ? ' active' : ''}" href="${href(base, routeOf(e.file))}"${on ? ' aria-current="page"' : ''}>${esc(e.title)}</a>`;
        any ||= on;
        if (!e.children.length) return `<li>${link}</li>`;
        const [inner, inside] = list(e.children, depth + 1);
        any ||= inside;
        if (depth === 0 && !link) return `<li class="nav-section"><p>${esc(e.title)}</p><ul>${inner}</ul></li>`;
        // A linked group: the title opens its page, the chevron folds its children.
        return `<li><details class="nav-group${link ? ' linked' : ''}"${inside || on ? ' open' : ''}><summary>${link || esc(e.title)}</summary><ul>${inner}</ul></details></li>`;
      })
      .join('');
    return [html, any];
  };
  return `<ul>${list(tree, 0)[0]}</ul>`;
}

/* ---------- Markdown dialect ---------- */
/** `--8<-- "labs/x/y.c"` or `--8<-- "labs/x/y.c:name"` (only the lines between `--8<-- [start:name]` and `[end:name]`). */
function excerpt(spec: string) {
  const [path, name] = spec.split(':');
  const src = sources[`../../${path}`];
  if (src === undefined) throw new Error(`--8<-- "${spec}": file not found`);
  if (!name) return src.trimEnd();
  const lines = src.split('\n');
  const at = (tag: string) => lines.findIndex((l) => l.includes(`--8<-- [${tag}:${name}]`));
  const start = at('start'), end = at('end');
  if (start < 0 || end < start) throw new Error(`--8<-- "${spec}": section not found`);
  // Markers of other snippets nested inside this one are not part of the code.
  const part = lines.slice(start + 1, end).filter((l) => !/--8<-- \[(start|end):/.test(l));
  const pad = Math.min(...part.filter((l) => l.trim()).map((l) => l.match(/^ */)![0].length));
  return part.map((l) => l.slice(pad)).join('\n');
}
export const include = (src: string) =>
  src.replace(/^([ \t]*)--8<--\s+"([^"]+)"[ \t]*$/gm, (_, indent: string, spec: string) => excerpt(spec).replace(/^/gm, indent));

/** The indented lines after line `i` (4 spaces or a tab), unindented; advances past them. */
function indented(lines: string[], i: number): [string[], number] {
  const body: string[] = [];
  while (i + 1 < lines.length && (/^( {4}|\t)/.test(lines[i + 1]) || lines[i + 1].trim() === '')) body.push(lines[++i].replace(/^( {4}|\t)/, ''));
  while (body.length && !body.at(-1)!.trim()) body.pop();
  return [body, i];
}

/** `!!! type "Title"` and collapsible `??? type "Title"` blocks, `=== "Tab"` groups, `$$…$$` math, `markdown` attributes on HTML. */
function preprocess(src: string): string {
  const out: string[] = [];
  const lines = src.split('\n');
  let fence = false;
  for (let i = 0; i < lines.length; i++) {
    const line = lines[i];
    if (/^\s*(```|~~~)/.test(line)) fence = !fence;
    // Consecutive `=== "Label"` blocks form one tab group (MkDocs Material content tabs).
    if (!fence && /^===\s+"[^"]*"\s*$/.test(line)) {
      const tabs: [string, string][] = [];
      for (;;) {
        const label = lines[i].match(/^===\s+"([^"]*)"/)![1];
        const [body, end] = indented(lines, i);
        tabs.push([label, preprocess(body.join('\n'))]);
        i = end;
        let next = i + 1;
        while (next < lines.length && lines[next].trim() === '') next++;
        if (next < lines.length && /^===\s+"[^"]*"\s*$/.test(lines[next])) i = next;
        else break;
      }
      out.push(
        '<div class="tabs"><div class="tab-bar" role="tablist">',
        ...tabs.map(([label], k) => `<button type="button" role="tab" aria-selected="${k === 0}" data-tab="${esc(label)}">${esc(label)}</button>`),
        '</div>',
        ...tabs.flatMap(([label, inner], k) => [`<div class="tab-panel" role="tabpanel" data-tab="${esc(label)}"${k ? ' hidden' : ''}>`, '', inner, '', '</div>']),
        '</div>',
        '',
      );
      continue;
    }
    const m = !fence && line.match(/^(!!!|\?\?\?\+?)\s+(\w+)(?:\s+"([^"]*)")?\s*$/);
    if (!m) {
      out.push(fence ? line : line.replace(/^(<\w+[^>]*?)\s+markdown(?:="[^"]*")?>/, '$1>'));
      continue;
    }
    const [body, end] = indented(lines, i);
    i = end;
    const title = m[3] ? (md.parseInline(m[3]) as string) : m[2][0].toUpperCase() + m[2].slice(1);
    const inner = preprocess(body.join('\n'));
    if (m[1] === '!!!') out.push(`<div class="admonition ${m[2]}"><p class="admonition-title">${title}</p>`, '', inner, '', '</div>', '');
    else out.push(`<details class="admonition ${m[2]}"${m[1].endsWith('+') ? ' open' : ''}><summary>${title}</summary>`, '', inner, '', '</details>', '');
  }
  return out
    .join('\n')
    .replace(/^[ \t]*\$\$[ \t]*\n([\s\S]*?)\n[ \t]*\$\$[ \t]*$/gm, (_, tex) => `<div class="math">${katex.renderToString(tex, { displayMode: true, throwOnError: false })}</div>\n`);
}

/* ---------- Step-by-step demos ---------- */
const labOf = (spec: string) => spec.replace(/(\.c)?(:.*)?$/, '');
/**
 * A ```demo block: a program followed one step at a time. The info string names the snippet shown (`demo labs/x/y.c:name`),
 * or nothing for a session without code. Lines, in order: an optional `$ command` (the lab itself if missing), then the steps:
 *   == Title        starts a step
 *   @ text          highlights the only code line that contains `text`; `@ first … last` a range
 *   ~ name: value   what a process, a thread or a variable looks like now
 *   > output        what the terminal prints now; {braces} mark what changes at every run
 *   ? question      asked before the rest of the step is shown, then `- option` lines and the right one as `+ option`
 *   anything else   the explanation
 * docs.ts turns the list into a player; without scripts every step is readable. scripts/check_demos.py runs the commands.
 */
function demo(body: string, spec: string) {
  const code = spec ? excerpt(spec).split('\n') : [];
  const lineWith = (what: string, from = 0) => {
    const exact = code.flatMap((l, i) => (i >= from && l.trim() === what ? [i] : []));
    const found = exact.length ? exact : code.flatMap((l, i) => (i >= from && l.includes(what) ? [i] : []));
    if (!found.length || (!from && found.length > 1)) throw new Error(`${ctx.file}: demo ${spec}: "${what}" is on ${found.length} lines`);
    return found[0];
  };
  const [head, ...parts] = body.split(/^== /m);
  const command = head.match(/^\$ (.+)$/m)?.[1] ?? `build/${labOf(spec)}`;
  const program = command.split(' ')[0];
  let before = new Map<string, string>(); // the state in the previous step
  const steps = parts.map((part) => {
    const [title, ...all] = part.trim().split('\n');
    const [ask, rest] = question(all);
    const of = (mark: string) => rest.filter((l) => l.startsWith(mark)).map((l) => l.slice(mark.length).trim());
    const lines = of('@').flatMap((range) => {
      const [first, last] = range.split(' … ');
      const a = lineWith(first), b = last ? lineWith(last, a + 1) : a;
      return Array.from({ length: b - a + 1 }, (_, i) => a + i);
    });
    const now = new Map(of('~').map((s) => s.split(/:\s*(.*)/s).slice(0, 2) as [string, string]));
    const state = [...now].map(([name, value]) => {
      const changed = before.has(name) && before.get(name) !== value;
      return `<div${changed ? ' class="changed"' : ''}><dt>${esc(name)}</dt><dd>${esc(value)}</dd></div>`;
    });
    if (now.size) before = now;
    const out = rest.filter((l) => /^>/.test(l)).map((l) => l.slice(2).replace(/\{([^}]*)\}/g, '$1'));
    const prose = rest.filter((l) => !/^[@~>]/.test(l)).join('\n').trim();
    return (
      `<li data-lines="${lines.join(' ')}"><p class="demo-title">${md.parseInline(title)}</p>` +
      ask +
      '<div class="demo-answer">' +
      (state.length ? `<dl class="demo-state">${state.join('')}</dl>` : '') +
      md.parse(prose) +
      (out.length ? `<pre class="demo-out">${esc(out.join('\n'))}</pre>` : '') +
      '</div></li>'
    );
  });
  const source = code.length
    ? `<div class="code"><span>${esc(spec.split(':')[0])}</span><button class="copy" type="button">Copia</button><pre tabindex="0"><code>${code.map((l) => `<span class="line">${highlight(l, 'c') || ' '}</span>`).join('')}</code></pre></div>`
    : '';
  return (
    `<section class="demo" aria-label="Dimostrazione passo per passo">${source}<ol class="demo-steps">${steps.join('')}</ol>` +
    `<div class="code demo-try"><span>Per provarlo</span><button class="copy" type="button">Copia</button><pre><code>${esc(`make ${program} && ${command}`)}</code></pre></div></section>\n`
  );
}

/** The question among some lines (`? question`, `- option`, `+ right option`) as HTML, and the lines left. */
function question(all: string[]): [string, string[]] {
  const asked = all.find((l) => l.startsWith('? '));
  if (!asked) return ['', all];
  const options = all.filter((l) => /^[-+] /.test(l));
  if (options.filter((o) => o.startsWith('+')).length !== 1) throw new Error(`${ctx.file}: "${asked}" needs one right option`);
  const list = options.map((o) => `<li${o[0] === '+' ? ' data-right' : ''}>${md.parseInline(o.slice(2))}</li>`);
  return [`<div class="demo-ask"><p>${md.parseInline(asked.slice(2))}</p><ul>${list.join('')}</ul></div>`, all.filter((l) => l !== asked && !options.includes(l))];
}
/** An ```ask block: a question on its own, answered before reading the explanation in its other lines. */
function askBox(body: string) {
  const [ask, rest] = question(body.split('\n'));
  return `<section class="ask" aria-label="Domanda">${ask}<div class="demo-answer">${md.parse(rest.join('\n'))}</div></section>\n`;
}

/** A ```explore block: a box where the reader changes the values (src/explore.ts). The first line is the title, the rest what to try. */
function explore(body: string, kind: string) {
  const [title, ...text] = body.split('\n');
  return (
    `<section class="explore" data-explore="${esc(kind)}" aria-label="Prova tu"><p class="explore-title">${md.parseInline(title)}</p>${md.parse(text.join('\n'))}` +
    '<noscript><p>Per cambiare i valori serve JavaScript.</p></noscript></section>\n'
  );
}

/* ---------- The page being rendered: its links, heading ids and table of contents depend on it ---------- */
let ctx = { file: '', base: '', seen: new Map<string, number>(), toc: [] as string[] };
/** Content images (`img/x.svg` next to a page) the pages use, to copy next to the generated HTML. */
export const images = new Set<string>();

const md = new Marked({ gfm: true });
md.use({
  // Inline `$…$` math; code spans and blocks are tokenized first, so `$` in code stays literal.
  extensions: [
    {
      name: 'math',
      level: 'inline',
      start: (src: string) => src.indexOf('$'),
      tokenizer(src: string) {
        const m = /^\$(?!\s)((?:\\\$|[^$\n]|\n(?!\s*\n))+?)(?<![\s\\])\$(?!\d)/.exec(src); // `\$` is a literal dollar; a formula may go on to the next line
        if (m) return { type: 'math', raw: m[0], text: m[1] };
      },
      renderer: (t) => katex.renderToString((t as Tokens.Generic).text, { throwOnError: false }),
    },
  ],
  renderer: {
    code({ text, lang }) {
      if (/^demo\b/.test(lang ?? '')) return demo(text, lang!.slice(4).trim());
      if (lang === 'ask') return askBox(text);
      if (/^explore\b/.test(lang ?? '')) return explore(text, lang!.slice(7).trim());
      const label = lang && lang !== 'text' ? `<span>${esc(lang)}</span>` : '<span></span>';
      return `<div class="code">${label}<button class="copy" type="button">Copia</button><pre><code class="lang-${esc(lang || 'text')}">${highlight(text, lang ?? '')}</code></pre></div>`;
    },
    // Stable ids, a permalink and an entry in the table of contents.
    heading({ tokens, depth }) {
      const inner = this.parser.parseInline(tokens);
      const label = text(inner);
      const key = slug(label) || 'section';
      const n = ctx.seen.get(key) ?? 0;
      ctx.seen.set(key, n + 1);
      const id = n ? `${key}_${n}` : key;
      if (depth === 1) return `<h1 id="${id}">${inner}</h1>\n`;
      if (depth < 4) ctx.toc.push(`<li class="h${depth}"><a href="#${id}">${esc(label)}</a></li>`);
      return `<h${depth} id="${id}">${inner}<a class="anchor" href="#${id}" aria-label="Link a questa sezione">#</a></h${depth}>\n`;
    },
    // .md links between pages become links to the generated pages; other sites open in a new tab.
    link({ href: ref, title, tokens }) {
      const inner = this.parser.parseInline(tokens);
      const t = title ? ` title="${esc(title)}"` : '';
      if (/^[a-z]+:/i.test(ref)) return `<a href="${esc(ref)}"${t} target="_blank" rel="noopener">${inner}</a>`;
      const m = ref.match(/^([^#]*\.md)(#.*)?$/);
      if (!m) return `<a href="${esc(ref)}"${t}>${inner}</a>`;
      const target = resolve(ctx.file, m[1]);
      if (!pages.has(target)) throw new Error(`${ctx.file}: link to missing page ${ref}`);
      return `<a href="${href(ctx.base, routeOf(target), m[2] ?? '')}"${t}>${inner}</a>`;
    },
    image({ href: src, title, text: alt }) {
      if (/^[a-z]+:/i.test(src)) return `<img src="${esc(src)}" alt="${esc(alt)}" loading="lazy">`;
      const path = resolve(ctx.file, src);
      images.add(path);
      const url = ctx.base + path;
      const img = `<img src="${url}" alt="${esc(alt)}"${title ? ` title="${esc(title)}"` : ''} loading="lazy">`;
      return path.endsWith('.svg') ? `<a class="figure-link" href="${url}" target="_blank" rel="noopener" title="Apri a grandezza piena">${img}</a>` : img;
    },
    // Tables scroll inside their own box on narrow screens.
    table(token) {
      return `<div class="table-wrap">${Renderer.prototype.table.call(this, token)}</div>\n`;
    },
  },
});

export interface Page {
  file: string;
  route: string;
  title: string;
  description: string;
  html: string;
  toc: string;
}

/** The first paragraph of a page as plain text, cut near 160 characters: the description search engines show. */
function describe(src: string) {
  const para =
    src
      .replace(/^# .*$/m, '')
      .split(/\n\s*\n/)
      .map((p) => p.trim())
      .find((p) => p && !/^(```|!!!|\?\?\?|===|\||#|-|\d+\.|<|\$\$|!\[|\[)/.test(p)) ?? '';
  const plain = para
    .replace(/\[([^\]]*)\]\([^)]*\)/g, '$1')
    .replace(/\$([^$]*)\$/g, (_, m: string) => m.replace(/\\[a-zA-Z]+/g, ' ').replace(/[{}\\]/g, '').replace(/\s+/g, ' ').trim())
    .replace(/[*`]/g, '')
    .replace(/\s+/g, ' ')
    .trim();
  return plain.length > 160 ? `${plain.slice(0, plain.lastIndexOf(' ', 157))}…` : plain;
}

/** Render the page `file` for a location whose way back to the docs root is `base`. */
export function renderPage(file: string, base: string): Page {
  const src = pages.get(file);
  if (src === undefined) throw new Error(`no page ${file}`);
  ctx = { file, base, seen: new Map(), toc: [] };
  const html = md.parse(preprocess(include(src))) as string;
  const title = text(html.match(/<h1[^>]*>(.*?)<\/h1>/s)?.[1] ?? order.find((o) => o.file === file)?.title ?? 'Documentazione');
  return { file, route: routeOf(file), title, description: describe(sourcePages.get(file) ?? src), html, toc: ctx.toc.length > 1 ? `<p>In questa pagina</p><ol>${ctx.toc.join('')}</ol>` : '' };
}

/* ---------- Search: titles, headings and text of every page, loaded by the browser on the first search ---------- */
const plain = (src: string) =>
  src
    .replace(/<[^>]+>/g, ' ')
    .replace(/!\[[^\]]*\]\([^)]*\)/g, '')
    .replace(/\[([^\]]*)\]\([^)]*\)/g, '$1')
    .replace(/[`*>#|]|\$\$/g, ' ')
    .replace(/\s+/g, ' ')
    .trim();
export function searchIndex() {
  const index: { u: string; t: string; h: string; x: string }[] = [];
  for (const { file } of order) {
    const src = sourcePages.get(file)!.replace(/```(?:d2|packet)[\s\S]*?```/g, ' ').replace(/^(?:```(?:demo|explore|ask).*|[@~] .*|\$ build.*)$/gm, ' ');
    const title = src.match(/^#\s+(.+)$/m)?.[1].replace(/`/g, '') ?? routeOf(file);
    for (const part of src.split(/^(?=#{2,3}\s)/m)) {
      const h = part.match(/^#{2,3}\s+(.+)$/m);
      const heading = h && part.startsWith('#') ? plain(h[1]) : '';
      index.push({ u: href('', routeOf(file), heading ? `#${slug(heading)}` : ''), t: title, h: heading, x: plain(heading ? part.slice(h![0].length) : part) });
    }
  }
  return index;
}
