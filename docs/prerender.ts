// After `vite build`: write the static pages into dist/, one docs/<route>/index.html per page, plus 404.html,
// sitemap.xml, search.json, llms.txt and llms-full.txt. src/site.ts renders them through Vite, so the d2 diagrams,
// the `--8<--` includes and import.meta.glob work exactly as in the dev server.
import { copyFile, mkdir, readFile, rm, writeFile } from 'node:fs/promises';
import { dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
import { createServer } from 'vite';

const at = (path: string) => fileURLToPath(new URL(path, import.meta.url));
const write = async (path: string, text: string) => {
  await mkdir(dirname(at(`dist/${path}`)), { recursive: true });
  await writeFile(at(`dist/${path}`), text);
};

const server = await createServer({ server: { middlewareMode: true }, appType: 'custom', logLevel: 'warn' });
try {
  const site = (await server.ssrLoadModule('/src/site.ts')) as typeof import('./src/site.ts');
  const template = await readFile(at('dist/docs.html'), 'utf8');
  for (const route of site.routes) await write(`docs/${route ? `${route}/` : ''}index.html`, site.pageHtml(template, route)!);
  await write('404.html', site.pageHtml(template, null, `${new URL(site.SITE).pathname}docs/`)!);
  for (const [path, text] of Object.entries(site.files())) await write(path, text);
  for (const img of site.usedImages()) {
    await mkdir(dirname(at(`dist/docs/${img}`)), { recursive: true });
    await copyFile(at(`content/${img}`), at(`dist/docs/${img}`));
  }
  await rm(at('dist/docs.html')); // only the template of the pages above
  console.log(`prerendered ${site.routes.length} pages`);
} finally {
  await server.close(); // also stops the d2 workers (diagrams.ts closeBundle)
}
