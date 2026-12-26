# sockets

Sezione 9.1 del programma. Teoria ed esercizi: [`docs/content/corso/9-1.md`](../../docs/content/corso/9-1.md).

| Programma | Che cosa mostra |
|---|---|
| [`tcp`](tcp.c) | server concorrente e client |
| [`udp`](udp.c) | datagrammi e ordine dei byte |
| [`socketpair`](socketpair.c) | due socket già connessi |
| [`servers`](servers.c) | server iterativo e concorrente: i tempi |
| [`options`](options.c) | tempo massimo, `MSG_WAITALL` e `SIGPIPE` |
| [`windows/tcp`](windows/tcp.c) | Winsock |
| [`windows/tcp-threads`](windows/tcp-threads.c) | un thread per ogni client |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/sockets/tcp && build/labs/sockets/tcp`.
`make windows` compila quelli per Windows.
