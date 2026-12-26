# Architettura del codice

Il codice è in C (standard C11 con le estensioni GNU) e non ha dipendenze. È diviso in tre livelli con scopi diversi:

```d2
direction: down
lib: "lib/\nmodelli: funzioni senza system call"
labs: "labs/\nprogrammi: UNIX e Windows"
calc: "tools/so-calc.c\ncalcolatrice"
tests: "tests/\nconfronto con risultati noti"
docs: "docs/content/\npagine che includono il codice"
calc -> lib
tests -> lib
tests -> calc
docs -> lib
docs -> labs
lib.class: accent
labs.class: accent
```

| Cartella | Contenuto |
|---|---|
| `lib/` | gli algoritmi che un programma non può eseguire davvero, perché stanno nel kernel: `sched` (scheduling), `memory` (partizioni, traduzione, sostituzione), `disk` (schedulazione, i-node), `mutex` (tutti gli ordini di esecuzione dei protocolli) |
| `labs/` | un programma breve per ogni argomento; `common.h` e `common-win.h` contengono le due funzioni comuni, `die` ed `expect` |
| `tools/` | [`so-calc`](so-calc.md), l'interfaccia dei modelli per gli esercizi |
| `tests/` | i test dei modelli e della calcolatrice |
| `scripts/` | controllo della struttura, verifica in Windows, esempi del docente |
| `docs/` | questo sito |

## Scelte

- **Ogni laboratorio si verifica da solo.** Stampa ciò che osserva e termina con un errore se il risultato non è quello
  atteso: `make labs` è quindi anche un test.
- **Ogni chiamata di sistema è controllata**, salvo dove il controllo nasconderebbe l'argomento.
- **Uno stile solo.** `.clang-format` lo definisce, `make format` lo applica, `make format-check` lo verifica. Vale anche
  per gli esempi del docente, che `make materiale` scarica in una cartella esclusa dal repository.
- **Due convenzioni sui nomi.** Ogni header comincia con `#pragma once`; i tipi definiti con `typedef` finiscono in `_t`
  (`job_t`, `message_t`). `make structure` le controlla.
- **Le dimostrazioni sono vere.** `make demos` esegue i programmi e confronta ciò che stampano con ciò che mostrano le
  pagine.
- **I modelli sono deterministici.** Ai casi di parità corrisponde una regola scritta, così gli esercizi hanno un solo
  risultato.

## Verifica automatica

A ogni modifica GitHub Actions esegue due lavori:

- in **Linux**: formattazione, test con il controllo degli accessi alla memoria, laboratori UNIX, struttura delle pagine;
- in **Windows**: test, calcolatrice e laboratori Windows, compilati con `gcc` ed eseguiti.
