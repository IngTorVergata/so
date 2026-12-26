# memory

Sezione 6.3 del programma. Teoria ed esercizi: [`docs/content/corso/6-3.md`](../../docs/content/corso/6-3.md).

| Programma | Che cosa mostra |
|---|---|
| [`mmap`](mmap.c) | pagine materializzate al primo accesso, private e condivise, protezione |
| [`mmap-file`](mmap-file.c) | un file modificato come memoria |
| [`shared-memory`](shared-memory.c) | memoria condivisa System V |
| [`first-touch`](first-touch.c) | il costo del primo accesso a una pagina |
| [`unmap`](unmap.c) | una sola pagina tolta da una mappatura |
| [`segments`](segments.c) | variabili per thread e registri di segmento |
| [`linux/break`](linux/break.c) | la fine dello heap (solo Linux) |
| [`windows/virtual-alloc`](windows/virtual-alloc.c) | riserva e commit |
| [`windows/file-mapping`](windows/file-mapping.c) | memoria condivisa con nome |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/memory/mmap && build/labs/memory/mmap`.
`make windows` compila quelli per Windows.
