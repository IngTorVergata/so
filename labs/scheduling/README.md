# scheduling

Sezione 3.2 del programma. Teoria ed esercizi: [`docs/content/corso/3-2.md`](../../docs/content/corso/3-2.md).

| Programma | Che cosa mostra |
|---|---|
| [`priority`](priority.c) | nice ereditato dai figli e, su Linux, affinità di processore |
| [`busy`](busy.c) | tempo di CPU di chi calcola e di chi dorme |
| [`windows/priority`](windows/priority.c) | classe di priorità, priorità del thread, affinità |
| [`windows/affinity`](windows/affinity.c) | un processo limitato a un solo processore |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/scheduling/priority && build/labs/scheduling/priority`.
`make windows` compila quelli per Windows.
