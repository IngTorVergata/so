# pipes-messages

Sezione 5.1 del programma. Teoria ed esercizi: [`docs/content/corso/5-1.md`](../../docs/content/corso/5-1.md).

| Programma | Che cosa mostra |
|---|---|
| [`pipe`](pipe.c) | fine dello stream e SIGPIPE |
| [`pipeline`](pipeline.c) | `ls / | wc -l` senza la shell |
| [`fifo`](fifo.c) | una pipe con nome |
| [`message-queue`](message-queue.c) | messaggi con un tipo |
| [`shell-pipes`](shell-pipes.c) | una shell con le pipe (con `-i` è interattiva) |
| [`request-reply`](request-reply.c) | un server con una coda di risposta per ogni client |
| [`windows/pipe`](windows/pipe.c) | l'output di un figlio letto da una pipe |
| [`windows/named-pipe`](windows/named-pipe.c) | server e client |
| [`windows/mailslot`](windows/mailslot.c) | messaggi interi |
| [`windows/shell-pipes`](windows/shell-pipes.c) | la stessa shell con `CreateProcess` |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/pipes-messages/pipe && build/labs/pipes-messages/pipe`.
`make windows` compila quelli per Windows.
