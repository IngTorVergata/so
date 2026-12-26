// The "Prova tu" boxes (```explore name): the reader changes a value and sees the answer at once. docs.ts loads this file
// only on the pages that have one. The controls stay in place: only the results are drawn again.
import { esc } from './highlight';
import { CRITICAL, diskSchedule, pageFaults, rival, schedule, start } from './models';

const show = (n: number) => String(Math.round(n * 100) / 100).replace('.', ',');

/** Adds a row of controls and a live area for the result; `draw` runs now and at every change. */
function panel(root: HTMLElement, controls: string, draw: () => string) {
  root.insertAdjacentHTML('beforeend', `<div class="explore-controls">${controls}</div><div class="explore-result" role="status"></div>`);
  const result = root.querySelector('.explore-result')!;
  const again = () => {
    for (const range of root.querySelectorAll<HTMLInputElement>('input[type="range"]')) range.nextElementSibling!.textContent = range.value;
    result.innerHTML = draw();
  };
  root.addEventListener('input', again);
  again();
  return again;
}
let names = 0;
const choice = (label: string, options: [string, string][]) => {
  const name = `explore-${names++}`;
  return (
    `<fieldset class="explore-choice"><legend>${label}</legend>` +
    options.map(([value, text], i) => `<label><input type="radio" name="${name}" value="${value}"${i ? '' : ' checked'}><span>${text}</span></label>`).join('') +
    '</fieldset>'
  );
};
const range = (label: string, min: number, max: number, value: number) =>
  `<label class="explore-range">${label}<input type="range" min="${min}" max="${max}" value="${value}"><output>${value}</output></label>`;
const list = (label: string, value: string) => `<label class="explore-list">${label}<input type="text" inputmode="numeric" value="${value}" spellcheck="false"></label>`;
const chosen = (root: HTMLElement) => root.querySelector<HTMLInputElement>('input[type="radio"]:checked')!.value;
const ranged = (root: HTMLElement) => [...root.querySelectorAll<HTMLInputElement>('input[type="range"]')].map((r) => Number(r.value));
/** At most `most` whole numbers up to `max`, or null: what the reader is typing may not be valid yet. */
function numbers(root: HTMLElement, most: number, max: number): number[] | null {
  const typed = root.querySelector<HTMLInputElement>('input[type="text"]')!.value.trim().split(/[\s,]+/);
  const all = typed.map(Number);
  return typed[0] && all.length <= most && all.every((n) => Number.isInteger(n) && n >= 0 && n <= max) ? all : null;
}
const chips = (state: [string, unknown][]) =>
  `<dl class="demo-state">${state.map(([name, value]) => `<div><dt>${name}</dt><dd>${esc(String(value))}</dd></div>`).join('')}</dl>`;

/** Buttons that move two threads forward, one operation at a time; `step` returns false if the thread cannot move. */
function machine(root: HTMLElement, buttons: string[], reset: () => void, step: (who: number) => void, draw: () => { html: string; stopped: boolean[] }) {
  root.insertAdjacentHTML(
    'beforeend',
    `<div class="explore-controls">${buttons.map((b) => `<button type="button">${b}</button>`).join('')}<button type="button" class="quiet">Ricomincia</button></div>` +
      '<div class="explore-result" role="status"></div>',
  );
  const all = [...root.querySelectorAll<HTMLButtonElement>('.explore-controls button')];
  const again = () => {
    const { html, stopped } = draw();
    root.querySelector('.explore-result')!.innerHTML = html;
    stopped.forEach((s, i) => all[i].setAttribute('aria-disabled', String(s)));
  };
  all.forEach((b, i) =>
    b.addEventListener('click', () => {
      if (b.getAttribute('aria-disabled') === 'true') return;
      if (i === buttons.length) reset();
      else step(i);
      again();
    }),
  );
  reset();
  again();
  return () => {
    reset();
    again();
  };
}

const kinds: Record<string, (root: HTMLElement) => void> = {
  scheduler(root) {
    const arrivals = [0, 2, 4, 5];
    const algorithms: [string, string][] = [['rr', 'Round-robin'], ['fcfs', 'FCFS'], ['spn', 'SPN'], ['srtn', 'SRTN']];
    const controls =
      choice('Algoritmo', algorithms) +
      range('Quanto (solo round-robin)', 1, 8, 2) +
      [7, 4, 1, 4].map((burst, i) => range(`Burst di ${'ABCD'[i]}, arriva a ${arrivals[i]}`, 1, 9, burst)).join('');
    panel(root, controls, () => {
      const [quantum, ...bursts] = ranged(root);
      const jobs = bursts.map((burst, i) => ({ arrival: arrivals[i], burst }));
      const policy = chosen(root);
      root.querySelector<HTMLInputElement>('input[type="range"]')!.disabled = policy !== 'rr';
      const cpu = schedule(jobs, policy, quantum);
      const waits = jobs.map((j, i) => cpu.lastIndexOf(i) + 1 - j.arrival - j.burst);
      const switches = cpu.filter((p, t) => t > 0 && p !== cpu[t - 1]).length;
      return (
        `<div class="gantt" role="img" aria-label="Uso della CPU: ${cpu.map((p) => 'ABCD'[p] ?? 'nessuno').join(' ')}">` +
        cpu.map((p, t) => `<span class="p${p}" title="Istante ${t}">${'ABCD'[p] ?? ''}</span>`).join('') +
        '</div>' +
        chips([['attesa media', show(waits.reduce((a, b) => a + b) / 4)], ['cambi di processo', switches], ...waits.map((w, i): [string, number] => [`attesa di ${'ABCD'[i]}`, w])])
      );
    });
  },

  disk(root) {
    const controls =
      choice('Algoritmo', [['fcfs', 'FCFS'], ['sstf', 'SSTF'], ['scan', 'SCAN'], ['cscan', 'C-SCAN']]) +
      range('Testina', 0, 199, 70) +
      list('Richieste, da 0 a 199', '95 20 110 65 150 40 72');
    panel(root, controls, () => {
      const tracks = numbers(root, 12, 199);
      if (!tracks) return '<p>Scrivi da 1 a 12 numeri fra 0 e 199, separati da spazi.</p>';
      const [head] = ranged(root);
      const { order, crossed } = diskSchedule(tracks, head, chosen(root));
      const x = (t: number) => 20 + (t / 199) * 560;
      const path = [head, ...order];
      const points = path.map((t, i) => [x(t), 16 + i * 22]);
      return (
        `<svg class="explore-plot" viewBox="0 0 600 ${path.length * 22 + 14}" role="img" aria-label="Percorso della testina: ${path.join(', ')}">` +
        `<polyline points="${points.map((p) => p.join()).join(' ')}"/>` +
        points.map(([px, py], i) => `<circle cx="${px}" cy="${py}" r="4"/><text x="${px > 540 ? px - 10 : px + 10}" y="${py + 4}"${px > 540 ? ' text-anchor="end"' : ''}>${path[i]}</text>`).join('') +
        '</svg>' +
        chips([['tracce attraversate', crossed], ['per richiesta', show(crossed / order.length)]])
      );
    });
  },

  pages(root) {
    const controls =
      choice('Algoritmo', [['fifo', 'FIFO'], ['lru', 'LRU'], ['opt', 'OPT']]) + range('Frame', 1, 6, 3) + list('Riferimenti', '1 2 3 4 1 2 5 1 2 3 4 5');
    panel(root, controls, () => {
      const refs = numbers(root, 20, 99);
      if (!refs) return '<p>Scrivi da 1 a 20 numeri di pagina, separati da spazi.</p>';
      const [frames] = ranged(root);
      const steps = pageFaults(refs, frames, chosen(root));
      const row = (i: number) => `<tr><th scope="row">frame ${i}</th>${steps.map((s) => `<td${s.at === i ? ` class="${s.fault ? 'fault' : 'hit'}"` : ''}>${s.frames[i] ?? ''}</td>`).join('')}</tr>`;
      return (
        `<div class="table-wrap" tabindex="0"><table class="frames"><thead><tr><th scope="col">pagina</th>${refs.map((r) => `<th scope="col">${r}</th>`).join('')}</tr></thead>` +
        `<tbody>${Array.from({ length: frames }, (_, i) => row(i)).join('')}<tr><th scope="row">fault</th>${steps.map((s) => `<td>${s.fault ? '*' : ''}</td>`).join('')}</tr></tbody></table></div>` +
        chips([['page fault', `${steps.filter((s) => s.fault).length} su ${refs.length}`]])
      );
    });
  },

  // counter++ by two threads: load, add, store. The reader is the scheduler.
  race(root) {
    const code = ['leggi il contatore', 'somma 1 al registro', 'scrivi il contatore'];
    let counter = 0, owner = -1, at = [0, 0], register: (number | null)[] = [null, null], log: string[] = [];
    const locked = () => root.querySelector<HTMLInputElement>('input[type="checkbox"]')!.checked;
    root.insertAdjacentHTML('beforeend', '<label class="explore-check"><input type="checkbox">Proteggi le tre operazioni con un mutex</label>');
    const restart = machine(
      root,
      ['Esegui un passo di A', 'Esegui un passo di B'],
      () => ((counter = 0), (owner = -1), (at = [0, 0]), (register = [null, null]), (log = [])),
      (who) => {
        const step = at[who]++;
        if (step === 0) register[who] = counter;
        if (step === 1) register[who]!++;
        if (step === 2) counter = register[who]!;
        owner = locked() && step < 2 ? who : -1;
        log.push(`${'AB'[who]}: ${code[step]}`);
      },
      () => {
        const over = at[0] === 3 && at[1] === 3;
        const next = (who: number) => (at[who] === 3 ? 'finito' : owner >= 0 && owner !== who ? 'in attesa del mutex' : code[at[who]]);
        return {
          stopped: [0, 1].map((who) => at[who] === 3 || (owner >= 0 && owner !== who)),
          html:
            chips([['contatore', counter], ['registro di A', register[0] ?? '?'], ['registro di B', register[1] ?? '?'], ['prossimo passo di A', next(0)], ['prossimo passo di B', next(1)]]) +
            (log.length ? `<ol class="explore-log">${log.map((l) => `<li>${l}</li>`).join('')}</ol>` : '') +
            (over
              ? `<p class="explore-verdict">${
                  counter === 2
                    ? 'Il contatore vale 2: un thread ha letto solo dopo la scrittura dell’altro.'
                    : 'Il contatore vale 1: un incremento è andato perso, perché entrambi hanno letto 0.'
                }</p>`
              : ''),
        };
      },
    );
    root.querySelector('input[type="checkbox"]')!.addEventListener('change', restart);
  },

  // Entering a critical section with reads and writes only: the reader looks for the order that breaks each attempt.
  protocols(root) {
    const raise = 'alza il proprio flag', look = 'guarda il flag dell’altro', turn = 'guarda il turno';
    const steps: Record<string, string[]> = {
      turn: [turn, turn],
      'check-then-set': [look, look, `${raise} ed entra`],
      'set-then-check': [raise, look],
      'back-off': [raise, look, `${raise} di nuovo`],
      dekker: [raise, look, turn, 'abbassa il proprio flag', turn, `${raise} di nuovo`],
      peterson: [raise, 'cede il turno all’altro', look, turn],
    };
    root.insertAdjacentHTML(
      'beforeend',
      choice('Tentativo', [['turn', '1. Turno'], ['check-then-set', '2. Controllo, poi dichiaro'], ['set-then-check', '3. Dichiaro, poi controllo'], ['back-off', '4. Rinuncio e riprovo'], ['dekker', 'Dekker'], ['peterson', 'Peterson']]),
    );
    let s = start();
    const restart = machine(
      root,
      ['Esegui un passo di A', 'Esegui un passo di B'],
      () => (s = start()),
      (who) => (s = rival(s, who, chosen(root))),
      () => {
        const inside = [0, 1].filter((who) => s.pc[who] === CRITICAL);
        // Nobody can change anything any more: each keeps reading the same values.
        const stuck = [0, 1].every((who) => JSON.stringify(rival(s, who, chosen(root))) === JSON.stringify(s));
        const next = (who: number) => (s.pc[who] === CRITICAL ? 'esce' : steps[chosen(root)][s.pc[who]]);
        return {
          stopped: [false, false],
          html:
            chips([['flag di A', s.flag[0]], ['flag di B', s.flag[1]], ['turno', 'AB'[s.turn]], ['nella sezione critica', inside.map((w) => 'AB'[w]).join(' e ') || 'nessuno'], ['prossimo passo di A', next(0)], ['prossimo passo di B', next(1)]]) +
            (inside.length === 2
              ? '<p class="explore-verdict">Sono dentro tutti e due: questo tentativo non garantisce la mutua esclusione.</p>'
              : stuck
                ? '<p class="explore-verdict">Stallo: ognuno attende l’altro e nessun passo cambia più nulla.</p>'
                : ''),
        };
      },
    );
    root.querySelector('fieldset')!.addEventListener('change', restart);
  },

  // The two semaphores of the bounded buffer: the reader decides who runs.
  buffer(root) {
    const slots = 4;
    let items: number[] = [], made = 0, taken = 0;
    machine(
      root,
      ['Il produttore scrive', 'Il consumatore legge'],
      () => ((items = []), (made = 0), (taken = 0)),
      (who) => {
        if (who === 0) items.push(made++);
        else taken = items.shift()! + 1;
      },
      () => {
        const full = items.length === slots, empty = items.length === 0;
        return {
          stopped: [full, empty],
          html:
            `<div class="slots">${Array.from({ length: slots }, (_, i) => {
              const item = items.find((n) => n % slots === i);
              return `<span${item === undefined ? '' : ' class="full"'}>${item ?? 'libero'}</span>`;
            }).join('')}</div>` +
            chips([['FREE', slots - items.length], ['FULL', items.length], ['prodotti', made], ['consumati', taken]]) +
            `<p>${full ? '<code>FREE</code> vale 0: il produttore si blocca finché qualcuno non legge.' : empty ? '<code>FULL</code> vale 0: il consumatore si blocca finché qualcuno non scrive.' : 'Nessuno dei due si blocca: possono procedere entrambi.'}</p>`,
        };
      },
    );
  },
};

for (const root of document.querySelectorAll<HTMLElement>('.explore')) kinds[root.dataset.explore!](root);
