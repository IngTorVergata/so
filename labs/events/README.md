# events

Sezione 8.1 del programma. Teoria ed esercizi: [`docs/content/corso/8-1.md`](../../docs/content/corso/8-1.md).

| Programma | Che cosa mostra |
|---|---|
| [`signals`](signals.c) | gestori, maschera, segnali pendenti, `EINTR` |
| [`termination`](termination.c) | terminazione normale o per segnale |
| [`segfault`](segfault.c) | un gestore di SIGSEGV che ripara l'accesso |
| [`sender`](sender.c) | numero del segnale e processo che lo ha inviato |
| [`alarm`](alarm.c) | una sveglia che si ripete |
| [`torn`](torn.c) | un gestore che vede un aggiornamento a metà |
| [`children`](children.c) | `SIGCHLD` gestito e ignorato |
| [`signal-threads`](signal-threads.c) | gestori del processo, maschere dei thread |
| [`windows/console-events`](windows/console-events.c) | un nuovo thread per ogni evento |
| [`windows/messages`](windows/messages.c) | messaggi evento e coda dei messaggi |
| [`windows/editor`](windows/editor.c) | una finestra con pulsanti e testo (con `-i` si vede) |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/events/signals && build/labs/events/signals`.
`make windows` compila quelli per Windows.
