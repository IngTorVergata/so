// Behaviour of the documentation pages. The pages arrive complete from the build (src/site.ts): this only adds the
// mobile menu, search, content tabs, the demos, copy buttons, the table of contents highlight and the hints on boxes that scroll.
import 'katex/dist/katex.min.css';
import { esc } from './highlight';

const $ = <T extends Element = HTMLElement>(s: string, root: ParentNode = document) => root.querySelector<T>(s)!;
const $$ = <T extends Element = HTMLElement>(s: string, root: ParentNode = document) => [...root.querySelectorAll<T>(s)];
const body = $('.doc-body');
const navEl = $('#doc-nav');
const tocEl = $('.doc-toc');
// Each page says how to get back to the docs root, where search.json lives.
const docsRoot = new URL($<HTMLMetaElement>('meta[name="so-docs"]')?.content ?? './', location.href);

$('.nav-link.active', navEl)?.scrollIntoView({ block: 'nearest' });

/* ---------- Content tabs: the same label is selected in every group of every page ---------- */
function selectTab(label: string) {
  for (const group of $$('.tabs', body)) {
    if (!$$('[role="tab"]', group).some((b) => b.dataset.tab === label)) continue;
    for (const b of $$('[role="tab"]', group)) b.setAttribute('aria-selected', String(b.dataset.tab === label));
    for (const p of $$('.tab-panel', group)) p.hidden = p.dataset.tab !== label;
  }
  markScrollers();
}

document.addEventListener('click', (e) => {
  const t = e.target as HTMLElement;
  const tabButton = t.closest<HTMLButtonElement>('.tab-bar [role="tab"]');
  if (tabButton) {
    localStorage.setItem('tab', tabButton.dataset.tab!);
    selectTab(tabButton.dataset.tab!);
    return;
  }
  const copy = t.closest<HTMLButtonElement>('.copy');
  if (copy) {
    void toClipboard(copyable(copy.parentElement!)).then((done) => {
      copy.textContent = done ? 'Copiato' : 'Non riuscito';
      setTimeout(() => (copy.textContent = 'Copia'), 1400);
    });
  }
});

/**
 * What the copy button takes: the code; of a terminal session (`$ command` lines) only the commands. Comments after a command
 * are left out, because the default shell of macOS would pass them to the program as arguments.
 */
function copyable(box: HTMLElement) {
  const code = $('code', box), lines = $$('.line', box); // the code of a demo has one element per line, without line breaks
  const all = lines.length ? lines.map((l) => l.textContent!.trimEnd()).join('\n') : code.textContent!;
  const session = all.split('\n').filter((l) => l.startsWith('$ ')).map((l) => l.slice(2));
  const commands = session.length ? session : code.className === 'lang-sh' ? all.split('\n') : [];
  return commands.length ? commands.map((l) => l.replace(/(^|\s+)# .*$/, '')).join('\n').trim() : all;
}
/** The clipboard API needs https or localhost and may be refused: then the old way, through a selected text field. */
async function toClipboard(text: string) {
  try {
    await navigator.clipboard.writeText(text);
    return true;
  } catch {
    const focused = document.activeElement as HTMLElement | null;
    const field = document.createElement('textarea');
    field.value = text;
    field.style.cssText = 'position:fixed;top:0;opacity:0';
    document.body.append(field);
    field.select();
    const done = document.execCommand('copy');
    field.remove();
    focused?.focus({ preventScroll: true });
    return done;
  }
}

/* ---------- Questions: the explanation after them stays hidden until the reader has answered ---------- */
/** Turns the options into buttons; `picked` runs with the chosen one. */
function askable(ask: HTMLElement, picked: (option: HTMLElement) => void) {
  for (const li of $$('li', ask)) {
    li.innerHTML = `<button type="button">${li.innerHTML}</button>`;
    li.firstElementChild!.addEventListener('click', (e) => picked(e.currentTarget as HTMLElement));
  }
}
/** Marks the right answer and the chosen one, if any, and says how it went. */
function settle(ask: HTMLElement, picked?: HTMLElement) {
  ask.classList.add('answered');
  for (const option of $$<HTMLButtonElement>('button', ask)) {
    option.disabled = true;
    if (option.parentElement!.hasAttribute('data-right')) option.dataset.mark = 'giusta';
    else if (option === picked) option.dataset.mark = 'la tua risposta';
  }
  const verdict = document.createElement('p');
  verdict.className = 'demo-verdict';
  verdict.tabIndex = -1;
  verdict.textContent = !picked ? 'Ecco la risposta.' : picked.parentElement!.hasAttribute('data-right') ? 'Esatto.' : 'Non è così: ecco perché.';
  ask.append(verdict);
  if (picked) verdict.focus({ preventScroll: true }); // the button that had the focus is now disabled
}
for (const box of $$('.ask', body)) {
  const ask = $('.demo-ask', box);
  askable(ask, (option) => (settle(ask, option), markScrollers()));
  box.classList.add('live');
}

/* ---------- Step-by-step demos: one step at a time, with its lines of code and the terminal so far ---------- */
for (const demo of $$('.demo', body)) {
  const steps = $$<HTMLLIElement>('.demo-steps > li', demo);
  const lines = $$('.line', demo);
  const code = demo.querySelector<HTMLElement>('.code:not(.demo-try) pre');
  const command = $('.demo-try code', demo).textContent!.split(' && ')[1];
  const nav = document.createElement('div');
  nav.className = 'demo-nav';
  nav.innerHTML =
    '<button type="button">Indietro</button><span role="status"></span><button type="button">Avanti</button>' +
    `<div class="demo-line">${steps.map((s, i) => `<button type="button" aria-label="Passo ${i + 1}: ${esc($('.demo-title', s).textContent!)}" title="${esc($('.demo-title', s).textContent!)}"></button>`).join('')}</div>`;
  const terminal = document.createElement('pre');
  terminal.className = 'demo-terminal';
  terminal.tabIndex = 0;
  terminal.setAttribute('aria-label', 'Terminale');
  $('.demo-steps', demo).before(nav);
  $('.demo-steps', demo).after(terminal);
  demo.classList.add('live');
  const [back, next, ...marks] = $$<HTMLButtonElement>('button', nav);
  let at = 0;
  // A step with a question hides its explanation and its output until the reader has answered, or gives up with "Avanti".
  const waiting = (s: HTMLElement) => s.querySelector('.demo-ask:not(.answered)') !== null;
  const answer = (s: HTMLElement, picked?: HTMLElement) => {
    settle($('.demo-ask', s), picked);
    show();
  };
  const show = () => {
    steps.forEach((s, i) => (s.hidden = i !== at));
    const on = steps[at].dataset.lines!.split(' ').filter(Boolean).map(Number);
    lines.forEach((l, i) => l.classList.toggle('on', on.includes(i)));
    if (code && on.length) {
      const first = lines[on[0]], last = lines[on.at(-1)!];
      const middle = (first.offsetTop + last.offsetTop + last.offsetHeight) / 2;
      code.scrollTop = Math.min(first.offsetTop - 16, middle - code.clientHeight / 2);
    }
    const asking = waiting(steps[at]);
    const out = steps.slice(0, at + 1).flatMap((s) => (waiting(s) ? [] : $$('.demo-out', s).map((o) => o.textContent)));
    terminal.textContent = [`$ ${command}`, ...out].join('\n');
    $('span', nav).textContent = `Passo ${at + 1} di ${steps.length}`;
    marks.forEach((m, i) => {
      m.classList.toggle('past', i <= at);
      if (i === at) m.setAttribute('aria-current', 'step');
      else m.removeAttribute('aria-current');
    });
    next.textContent = asking ? 'Mostra' : 'Avanti';
    // aria-disabled keeps the focus on the button at the first and at the last step.
    back.setAttribute('aria-disabled', String(at === 0));
    next.setAttribute('aria-disabled', String(at === steps.length - 1 && !asking));
  };
  const go = (to: number) => {
    at = Math.max(0, Math.min(steps.length - 1, to));
    show();
  };
  for (const ask of $$('.demo-ask', demo)) askable(ask, (option) => answer(steps[at], option));
  const forward = () => (waiting(steps[at]) ? answer(steps[at]) : go(at + 1));
  back.addEventListener('click', () => go(at - 1));
  next.addEventListener('click', forward);
  marks.forEach((m, i) => m.addEventListener('click', () => go(i)));
  nav.addEventListener('keydown', (e) => {
    if (e.key === 'ArrowLeft') go(at - 1);
    else if (e.key === 'ArrowRight') forward();
    else return;
    e.preventDefault();
  });
  show();
}
if ($$('.explore', body).length) void import('./explore');

/* ---------- Boxes wider than the column scroll sideways; docs.css fades the side that hides content ---------- */
function markScroll(el: HTMLElement) {
  const more = el.scrollWidth - el.clientWidth > 1;
  const end = el.scrollLeft + el.clientWidth >= el.scrollWidth - 1;
  el.classList.toggle('scrolls', more);
  el.classList.toggle('mid', more && el.scrollLeft > 0 && !end);
  el.classList.toggle('end', more && end);
}
function markScrollers() {
  for (const el of $$('.diagram, .table-wrap, .math, .code pre', body)) markScroll(el);
}
body.addEventListener('scroll', (e) => (e.target as HTMLElement).classList?.contains('scrolls') && markScroll(e.target as HTMLElement), true);
addEventListener('resize', markScrollers, { passive: true });
// Hidden boxes have no width: measure again when a solution opens or the math fonts arrive.
body.addEventListener('toggle', markScrollers, true);

/* ---------- Table of contents: highlight the section being read ---------- */
function spy() {
  const links = $$<HTMLAnchorElement>('a', tocEl);
  let active: HTMLAnchorElement | undefined;
  for (const a of links) {
    const h = document.getElementById(decodeURIComponent(a.hash.slice(1)));
    if (h && h.getBoundingClientRect().top < innerHeight / 3) active = a; // the section in the top third is the one being read
  }
  for (const a of links) a.classList.toggle('active', a === (active ?? links[0]));
}
addEventListener('scroll', spy, { passive: true });
void document.fonts.ready.then(() => (markScrollers(), spy()));

/* ---------- Mobile drawer ---------- */
const menu = $<HTMLButtonElement>('.doc-menu');
const scrim = $('.doc-scrim');
function setDrawer(open: boolean) {
  document.body.classList.toggle('nav-open', open);
  menu.setAttribute('aria-expanded', String(open));
  menu.setAttribute('aria-label', open ? 'Chiudi l’indice' : 'Apri l’indice');
  scrim.hidden = !open;
}
menu.addEventListener('click', () => setDrawer(!document.body.classList.contains('nav-open')));
scrim.addEventListener('click', () => setDrawer(false));
addEventListener('keydown', (e) => e.key === 'Escape' && setDrawer(false));

/* ---------- Search over titles, headings and text of every page (search.json, fetched on first use) ---------- */
interface Hit {
  u: string; // link from the docs root, with the anchor
  t: string; // page title
  h: string; // heading
  x: string; // text
}
let index: Hit[] = [];
let loading: Promise<void> | undefined;
const load = () => (loading ??= fetch(new URL('search.json', docsRoot)).then(async (r) => void (index = await r.json())));

const input = $<HTMLInputElement>('.doc-search input');
const results = $<HTMLOListElement>('#doc-results');
let cursor = -1;
async function search() {
  await load();
  const terms = input.value.toLowerCase().split(/\s+/).filter(Boolean);
  cursor = -1;
  if (!terms.length) return void (results.hidden = true);
  const scored = index
    .map((h) => {
      const t = h.t.toLowerCase(), hd = h.h.toLowerCase(), x = h.x.toLowerCase();
      let score = 0;
      for (const term of terms) {
        const s = (t.includes(term) ? 10 : 0) + (hd.includes(term) ? 5 : 0) + (x.includes(term) ? 1 : 0);
        if (!s) return null;
        score += s;
      }
      return { h, score };
    })
    .filter((r) => r !== null)
    .sort((a, b) => b.score - a.score)
    .slice(0, 10);
  const mark = (s: string) => esc(s).replace(new RegExp(`(${terms.map((t) => esc(t).replace(/[.*+?^${}()|[\]\\]/g, '\\$&')).join('|')})`, 'gi'), '<mark>$1</mark>');
  results.innerHTML = scored.length
    ? scored
        .map(({ h }) => {
          const at = Math.max(0, h.x.toLowerCase().indexOf(terms[0]) - 40);
          const snippet = (at ? '…' : '') + h.x.slice(at, at + 140) + '…';
          return `<li role="option"><a href="${new URL(h.u, docsRoot).href}"><b>${mark(h.t)}${h.h ? ` <span>› ${mark(h.h)}</span>` : ''}</b><small>${mark(snippet)}</small></a></li>`;
        })
        .join('')
    : '<li class="empty">Nessun risultato</li>';
  results.hidden = false;
}
input.addEventListener('input', () => void search());
input.addEventListener('focus', () => (input.value ? void search() : void load()));
input.addEventListener('keydown', (e) => {
  const items = $$<HTMLAnchorElement>('a', results);
  if (e.key === 'ArrowDown' || e.key === 'ArrowUp') {
    e.preventDefault();
    cursor = (cursor + (e.key === 'ArrowDown' ? 1 : -1) + items.length) % items.length;
    items.forEach((a, i) => a.classList.toggle('on', i === cursor));
  } else if (e.key === 'Enter' && items.length) {
    items[Math.max(cursor, 0)].click();
  } else if (e.key === 'Escape') {
    results.hidden = true;
    input.blur();
  }
});
document.addEventListener('pointerdown', (e) => !(e.target as Element).closest('.doc-search') && (results.hidden = true));
addEventListener('keydown', (e) => {
  if (e.key === '/' && !(e.target as Element).closest('input, textarea')) {
    e.preventDefault();
    input.focus();
  }
});

const tab = localStorage.getItem('tab');
if (tab) selectTab(tab);
markScrollers();
spy();
