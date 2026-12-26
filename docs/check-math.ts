// Render every $$…$$ and $…$ formula of content/ with KaTeX in strict mode (outside code), failing on errors: the site
// itself renders a broken formula in red without stopping the build. Usage, from docs/, after a build: node check-math.ts
import { existsSync, readdirSync, readFileSync, statSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import katex from 'katex';

const content = fileURLToPath(new URL('content', import.meta.url));
const walk = (d: string): string[] =>
  readdirSync(d).flatMap((f) => (statSync(join(d, f)).isDirectory() ? walk(join(d, f)) : f.endsWith('.md') ? [join(d, f)] : []));
let bad = 0, n = 0;
for (const file of walk(content)) {
  let src = readFileSync(file, 'utf8').replace(/```[\s\S]*?```/g, '');
  const check = (tex: string, display: boolean) => {
    n++;
    try {
      katex.renderToString(tex, { displayMode: display, throwOnError: true, strict: 'ignore' });
    } catch (e) {
      bad++;
      console.log(`${file}: ${(e as Error).message.split('\n')[0]}\n   ${tex.slice(0, 120)}`);
    }
  };
  src = src.replace(/^[ \t]*\$\$[ \t]*\n([\s\S]*?)\n[ \t]*\$\$[ \t]*$/gm, (_, t: string) => (check(t, true), ''));
  src = src.replace(/`[^`\n]*`/g, '');
  for (const m of src.matchAll(/\$((?:\\\$|[^$\n]|\n(?!\s*\n))+?)\$/g)) check(m[1], false);
}
// The built pages, if there are any: no Markdown or formula may be left as plain text outside the code.
const dist = fileURLToPath(new URL('dist/docs', import.meta.url));
const built = (d: string): string[] =>
  readdirSync(d).flatMap((f) => (statSync(join(d, f)).isDirectory() ? built(join(d, f)) : f.endsWith('.html') ? [join(d, f)] : []));
for (const file of existsSync(dist) ? built(dist) : []) {
  const text = readFileSync(file, 'utf8').replace(/<(script|style|pre|code|annotation)\b[\s\S]*?<\/\1>/g, '').replace(/<[^>]+>/g, '');
  for (const line of text.split('\n')) {
    if (!/\$|\*\*|`|--8<--|\]\([\w./#:-]+\)|^\s*(!!!|\?\?\?|===|\|)/.test(line)) continue;
    bad++;
    console.log(`${file}: not rendered\n   ${line.trim().slice(0, 120)}`);
  }
}
console.log(`${n} formulas, ${bad} errors`);
process.exit(bad ? 1 : 0);
