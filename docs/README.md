# docs: il sito di so

Un sito statico, tutto in TypeScript (anche gli script di build), con Vite e senza framework. Ogni pagina Markdown di
[`content/`](content/) diventa in fase di build un file HTML completo, con formule, diagrammi e codice già pronti: si
legge anche senza JavaScript, e così la leggono i motori di ricerca e gli assistenti AI.

- `index.html` (`src/landing.css`): la presentazione con le nove parti del corso.
- `src/render.ts`: dal Markdown all'HTML (riquadri, schede, formule KaTeX, codice evidenziato, inclusioni `--8<--`).
  I diagrammi li disegna `diagrams.ts` mentre i file vengono caricati.
- `src/site.ts`: compone ogni pagina nel modello `docs.html` (indice laterale da `content/SUMMARY.md`, titolo,
  descrizione, URL canonico, Open Graph, dati strutturati JSON-LD) e genera `sitemap.xml`, `docs/search.json`,
  `llms.txt` e `llms-full.txt` (l'indice e il testo completo per gli assistenti AI, secondo <https://llmstxt.org>).
- `prerender.ts`: dopo `vite build` scrive le pagine in `dist/docs/<percorso>/index.html` e la pagina `404.html`.
  In sviluppo le stesse pagine le serve il plugin `pages()` di `vite.config.ts`.
- `src/docs.ts` (`src/docs.css`): il poco JavaScript delle pagine: menu su telefono, ricerca, schede, pulsanti
  "Copia", evidenziazione dell'indice della pagina.

Gli indirizzi seguono i file: `content/corso/1-1.md` è `docs/corso/1-1/`, `content/corso/index.md` è `docs/corso/`.

```sh
npm install
npm run dev       # sito di sviluppo, http://localhost:5173
npm run build     # controllo dei tipi (tsc), poi sito statico in dist/ (pagine, sitemap, llms.txt)
node check-math.ts   # controlla tutte le formule con KaTeX in modo stretto
rm -rf node_modules/.cache/so-diagrams   # ridisegna tutti i diagrammi da capo (di solito non serve)
```

Dalla radice del repository, `make docs` e `make site` fanno lo stesso. `.github/workflows/pages.yml` pubblica
`docs/dist` su GitHub Pages, all'indirizzo <https://ingtorvergata.github.io/so/>, a ogni push su `main`; per le
pull request controlla soltanto che il sito si costruisca. Una volta sola, un amministratore dell'organizzazione deve
scegliere **Settings → Pages → Source: GitHub Actions**. Il sito usa URL relativi (`base: './'` in `vite.config.ts`),
quindi funziona sotto `/so/` senza configurazione.

## Scrivere le pagine

- Ogni file `content/**/*.md` è una pagina; i file il cui nome inizia con `_` sono bozze.
- `content/SUMMARY.md` è l'indice laterale. I link fra pagine sono link `.md` relativi.
- Italiano per la prosa; codice, commenti e output dei programmi in inglese.
- Oltre al Markdown: formule `$…$` e `$$…$$`; riquadri `!!! note "Titolo"` e, richiudibili, `??? tip "Titolo"`, con il
  corpo rientrato di 4 spazi **e il marcatore a inizio riga** (dentro un altro riquadro va bene, dentro una voce di
  elenco no); schede `=== "macOS"`; blocchi ` ```packet ` per i formati a campi di bit (`0-15 Campo`, `*` finale per
  evidenziare, prima riga `bits 16` per righe da 16 bit).
- Gli esercizi sono riquadri `!!! question "Esercizio N · Titolo"` con dentro la soluzione `??? success "Soluzione"`,
  svolta per passi numerati.
- Blocchi ` ```d2 ` ([D2](https://d2lang.com)), con le classi `X.class: accent | soft | muted | blank | group`. Tre
  regole tengono i diagrammi leggibili:
    1. **grafi** (nodi e archi): contenitori ammessi solo **senza griglia**; `direction: right` fino a 4–5 nodi in
       fila, altrimenti `direction: down`, perché i diagrammi troppo larghi scorrono;
    2. **griglie** (tabelle, timeline, pile, tabelle disegnate): **nessun arco**; `grid-rows` va scritto **prima** di
       `grid-columns`, così le celle si riempiono per righe; le celle vuote hanno `class: blank`;
    3. **scambi di messaggi**: `shape: sequence_diagram`, con eventuali gruppi.
  `link`, `label`, `style`, `shape` sono parole chiave di D2, non usarle come id.
- Dimostrazioni passo per passo: dopo la teoria, un titolo `### In pratica: …` e un blocco ` ```demo labs/x/y.c:nome `. Dentro,
  `== Titolo` apre un passo, `@ testo` evidenzia la riga di codice che lo contiene (`@ inizio … fine` per più righe),
  `~ nome: valore` mostra lo stato, `> testo` l'uscita del terminale, con `{…}` attorno a ciò che cambia ogni volta. Senza un
  file, la prima riga è il comando: `$ build/so-calc …`. `make demos` controlla le uscite; ogni dimostrazione va elencata in
  `content/corso/dimostrazioni.md`. In un passo si può far prevedere il risultato: `? domanda`, poi le risposte, una per riga,
  `- sbagliata` e `+ giusta`.
- Domande fuori dalle dimostrazioni: un blocco ` ```ask ` con le stesse righe `?`, `-`, `+` e poi la spiegazione.
- Ogni sezione inizia con il riquadro «Che cosa serve sapere» e si chiude, prima degli esercizi, con «In breve». Le parti da
  rimandare iniziano con «Approfondimento».
- Riquadri «Prova tu»: un blocco ` ```explore nome ` con un titolo e una frase; i comandi sono in `src/explore.ts`, i modelli in
  `src/models.ts`. `make models` li confronta con quelli in C.
- Una riga `--8<-- "labs/x/y.c:nome"` dentro un blocco di codice inserisce le righe fra
  `// --8<-- [start:nome]` e `// --8<-- [end:nome]` del file vero: il codice mostrato non invecchia.
  `scripts/check_structure.py` controlla che ogni inclusione esista.
