import { readFile } from 'node:fs/promises';
import { fileURLToPath } from 'node:url';
import { defineConfig, type Plugin } from 'vite';
import { diagrams } from './diagrams.ts';

const page = (name: string) => fileURLToPath(new URL(name, import.meta.url));

/** In `npm run dev`, serve docs/<route>/ the way prerender.ts writes it after a build. */
function pages(): Plugin {
  return {
    name: 'so-pages',
    configureServer(server) {
      server.middlewares.use(async (req, res, next) => {
        const path = decodeURIComponent(new URL(req.url!, 'http://dev').pathname);
        if (path === '/docs' || (path.startsWith('/docs/') && !path.endsWith('/') && !/\.\w+$/.test(path))) {
          res.writeHead(301, { Location: `${path}/` }); // relative links in the pages need the trailing slash
          return void res.end();
        }
        if (!path.startsWith('/docs/')) return next();
        try {
          const site = (await server.ssrLoadModule('/src/site.ts')) as typeof import('./src/site.ts');
          const rel = path.slice('/docs/'.length);
          if (rel === 'search.json') return void res.end(site.files()['docs/search.json']);
          if (/\.\w+$/.test(rel)) return void res.end(await readFile(page(`content/${rel}`))); // images next to a page
          const html = site.pageHtml(await readFile(page('docs.html'), 'utf8'), rel.replace(/\/$/, ''));
          res.statusCode = html ? 200 : 404;
          res.setHeader('Content-Type', 'text/html');
          res.end(await server.transformIndexHtml(path, html ?? site.pageHtml(await readFile(page('docs.html'), 'utf8'), null, '/docs/')!));
        } catch (e) {
          next(e);
        }
      });
    },
  };
}

export default defineConfig({
  // Relative URLs: the same build works locally and on GitHub Pages under https://ingtorvergata.github.io/so/
  base: './',
  // ```d2 and ```packet blocks are drawn at build time (diagrams.ts); pages() serves the docs pages in development.
  plugins: [diagrams(), pages()],
  // The pages are in content/ and include the real sources in ../lib, ../tools and ../labs.
  server: { fs: { allow: ['..'] } },
  // docs.html is the template of every docs page: prerender.ts fills it after the build.
  build: { rolldownOptions: { input: { main: page('index.html'), docs: page('docs.html') } } },
});
