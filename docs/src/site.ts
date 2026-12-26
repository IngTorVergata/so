// The static site: one HTML file per page, complete without JavaScript, with the metadata search engines read
// (title, description, canonical URL, Open Graph, JSON-LD), plus sitemap.xml, search.json, and llms.txt /
// llms-full.txt for AI assistants. Used by prerender.ts after `vite build` and by the dev server (vite.config.ts).
import { esc } from './highlight';
import { href, images, navHtml, order, renderPage, routeOf, searchIndex, sourcePages, include, up } from './render';

export const SITE = 'https://ingtorvergata.github.io/so/';
const REPO = 'https://github.com/IngTorVergata/so';
const SUMMARY_LINE =
  'Sistemi Operativi (Università di Roma Tor Vergata) sezione per sezione: teoria in italiano con diagrammi ed esercizi ' +
  'svolti, programmi in C per UNIX e Windows e modelli in C testati per scheduling, memoria e disco.';

/** Every page, in reading order, by route (`''` is the docs home). */
export const routes = order.map((o) => routeOf(o.file));
const fileOf = new Map(order.map((o) => [routeOf(o.file), o.file]));
const url = (route: string) => `${SITE}docs/${route ? `${route}/` : ''}`;
const json = (data: unknown) => JSON.stringify(data).replace(/</g, '\\u003c');

/** Put `content` inside the empty element that `open` starts in the template. */
function fill(html: string, open: string, content: string) {
  const at = html.indexOf(open);
  if (at < 0) throw new Error(`docs.html: missing ${open}`);
  const end = html.indexOf('</', at + open.length);
  return html.slice(0, at + open.length) + content + html.slice(end);
}

/**
 * The page of `route` (or the "not found" page for `null`) in the docs.html `template`. `base` leads back to the
 * docs root and defaults to the relative path of a file at docs/<route>/index.html; the 404 page passes an
 * absolute one, since GitHub Pages serves it at any depth.
 */
export function pageHtml(template: string, route: string | null, base = route === null ? '' : up(route)) {
  const file = route === null ? undefined : fileOf.get(route);
  if (route !== null && !file) return null;
  const page = file
    ? renderPage(file, base)
    : { title: 'Pagina non trovata', description: '', toc: '', html: `<h1>Pagina non trovata</h1><p>Questo indirizzo non corrisponde a nessuna pagina. <a href="${href(base, '')}">Torna all’inizio della documentazione</a> o usa la ricerca.</p>` };
  const i = file ? order.findIndex((o) => o.file === file) : -1;
  const entry = order[i];
  const title = route === '' ? 'so — Sistemi Operativi in C' : `${page.title} — so`;
  const description = page.description || SUMMARY_LINE;

  let head = `<title>${esc(title)}</title>\n    <meta name="description" content="${esc(description)}" />\n    <meta name="so-docs" content="${base || './'}" />`;
  if (file) {
    const canonical = url(route!);
    const crumbs = [
      { name: 'so', item: SITE },
      { name: 'Documentazione', item: url('') },
      ...(route ? [{ name: page.title, item: canonical }] : []),
    ];
    head += `
    <link rel="canonical" href="${canonical}" />
    <meta property="og:type" content="article" />
    <meta property="og:site_name" content="so" />
    <meta property="og:locale" content="it_IT" />
    <meta property="og:title" content="${esc(page.title)}" />
    <meta property="og:description" content="${esc(description)}" />
    <meta property="og:url" content="${canonical}" />
    <meta name="twitter:card" content="summary" />
    <script type="application/ld+json">${json({
      '@context': 'https://schema.org',
      '@graph': [
        {
          '@type': ['TechArticle', 'LearningResource'],
          headline: page.title,
          description,
          url: canonical,
          inLanguage: 'it',
          learningResourceType: 'appunti con esercizi svolti',
          educationalLevel: 'università',
          about: ['Sistemi Operativi', ...(entry?.trail.slice(1) ?? [])],
          isPartOf: { '@type': 'WebSite', name: 'so', url: SITE },
          license: 'https://opensource.org/licenses/MIT',
        },
        { '@type': 'BreadcrumbList', itemListElement: crumbs.map((c, k) => ({ '@type': 'ListItem', position: k + 1, ...c })) },
      ],
    })}</script>`;
  } else head += '\n    <meta name="robots" content="noindex" />';

  const pager = (o: (typeof order)[number] | undefined, rel: string, label: string) =>
    o ? `<a class="${rel}" href="${href(base, routeOf(o.file))}"><span>${label}</span>${esc(o.title)}</a>` : '<span></span>';
  let html = template
    .replace(/<title>[\s\S]*?<\/title>\s*<meta name="description"[^>]*>/, head)
    // Assets and the home link are written relative to the site root: rewrite them for this page's depth.
    .replace(/(href|src)="\.\//g, `$1="${base.startsWith('/') ? base.replace(/docs\/$/, '') : `${base}../`}`);
  html = fill(html, '<nav id="doc-nav" class="doc-nav" aria-label="Indice della documentazione">', navHtml(file ?? '', base));
  html = fill(html, '<p class="doc-crumbs" aria-label="Percorso">', ['Documentazione', ...(entry?.trail ?? [])].map(esc).join('<span aria-hidden="true">/</span>'));
  html = fill(html, '<article class="doc-body">', page.html);
  html = fill(html, '<nav class="doc-pager" aria-label="Pagina precedente e successiva">', file ? pager(order[i - 1], 'prev', 'Precedente') + pager(order[i + 1], 'next', 'Successiva') : '');
  html = fill(html, '<p class="doc-source">', file ? `Hai trovato un errore? <a href="${REPO}/edit/main/docs/content/${esc(file)}" target="_blank" rel="noopener">Modifica <code>docs/content/${esc(file)}</code> su GitHub</a>` : '');
  return fill(html, '<aside class="doc-toc" aria-label="In questa pagina">', page.toc);
}

/** llms.txt (https://llmstxt.org): what the site is and where each page is, for AI assistants. */
function llms() {
  const groups = new Map<string, string[]>();
  for (const { file, title, trail } of order) {
    const group = trail[0] ?? 'Inizio';
    const description = renderPage(file, '').description;
    groups.set(group, [...(groups.get(group) ?? []), `- [${title}](${url(routeOf(file))}): ${description}`]);
  }
  return [
    '# so',
    '',
    `> ${SUMMARY_LINE}`,
    '',
    'Progetto di studio indipendente, non affiliato all’università né al docente. Le note sono originali e seguono il ' +
      'programma ufficiale del corso; il codice C usa solo la libreria standard e le API di sistema, con licenza MIT OR Apache-2.0. ' +
      `Sorgenti: ${REPO}`,
    '',
    ...[...groups].flatMap(([group, lines]) => [`## ${group}`, '', ...lines, '']),
    '## Optional',
    '',
    `- [Testo completo](${SITE}llms-full.txt): tutte le pagine in un solo file Markdown, con il codice incluso`,
    '',
  ].join('\n');
}

/** Every page as Markdown in reading order, with the included code in place and diagrams as their D2 source. */
function llmsFull() {
  return [`# so\n\n> ${SUMMARY_LINE}\n\nSito: ${SITE} · Sorgenti: ${REPO}\n`]
    .concat(order.map(({ file }) => `\n---\n\nPagina: ${url(routeOf(file))}\n\n${include(sourcePages.get(file)!).trim()}\n`))
    .join('');
}

const sitemap = () =>
  `<?xml version="1.0" encoding="UTF-8"?>\n<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">\n${[SITE, ...routes.map(url)]
    .map((u) => `  <url><loc>${u}</loc></url>`)
    .join('\n')}\n</urlset>\n`;

/** The files beside the pages, by path in dist/. */
export const files = (): Record<string, string> => ({
  'sitemap.xml': sitemap(),
  'llms.txt': llms(),
  'llms-full.txt': llmsFull(),
  'docs/search.json': JSON.stringify(searchIndex()),
});

/** Content images used by the pages, as paths under content/ (and under docs/ in the site). */
export const usedImages = () => [...images];
