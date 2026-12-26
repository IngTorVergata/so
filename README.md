# so: Sistemi Operativi in C

Note, programmi ed esercizi che seguono, sezione per sezione, il
[corso di Sistemi Operativi](https://francescoquaglia.github.io/TEACHING/SISTEMI-OPERATIVI/CURRENT/index.html)
dell'Università di Roma Tor Vergata (prof. Francesco Quaglia, 9 CFU). Ogni sezione ha una pagina con la teoria e i diagrammi,
programmi brevi in C per UNIX e per Windows, esercizi svolti.

> **Progetto di studio indipendente**, non affiliato all'università né al docente. Le note non sostituiscono il materiale del
> corso.

**Sito:** <https://ingtorvergata.github.io/so/> (sorgenti in [`docs/`](docs/)).

## Il programma, in codice

| Parte | Argomenti | Codice |
|---|---|---|
| 1 · Introduzione | time-sharing, system call, ambiente di esecuzione, buffer overflow | `labs/c-basics` |
| 2 · Processi e thread | stati, `fork`/`exec`/`wait`, `CreateProcess`, pthread | `labs/processes`, `labs/threads` |
| 3 · Scheduling | FCFS, RR, SPN, SRTN, HRRN, feedback, UNIX e Windows | `lib/sched`, `labs/scheduling` |
| 4 · File system | allocazione, i-node, buffer cache, disco, permessi, ACL | `lib/disk`, `labs/files` |
| 5 · Comunicazione | pipe, FIFO, named pipe, code di messaggi, mailslot | `labs/pipes-messages` |
| 6 · Memoria | partizioni, paginazione, sostituzione, `mmap`, `VirtualAlloc` | `lib/memory`, `labs/memory` |
| 7 · Sincronizzazione | Dekker, Peterson, spinlock, semafori, oggetti di Windows | `lib/mutex`, `labs/synchronization` |
| 8 · Eventi | segnali, eventi della console, messaggi | `labs/events` |
| 9 · Servizi di rete | TCP, UDP, `socketpair`, Winsock | `labs/sockets` |

## Comandi

```bash
make check                 # formattazione, test, laboratori UNIX, struttura, dimostrazioni
make labs                  # solo i laboratori UNIX
sh scripts/windows.sh      # in Windows (MSYS2): test e laboratori Windows
make build/so-calc         # la calcolatrice per gli esercizi
make format                # clang-format su tutti i sorgenti
make materiale             # scarica e formatta gli esempi del docente (cartella ignorata da git)
make docs                  # anteprima del sito, per chi lo modifica (vedi docs/README.md)
```

Servono un compilatore C e `make`; `make check` usa anche `clang-format` e Python.

## Licenza

Codice e note originali con licenza MIT OR Apache-2.0 (vedi `LICENSE-MIT` e `LICENSE-APACHE`). Non copiare testo, figure o
esercizi dei libri o delle slide del corso: il programma fa solo da indice degli argomenti.
