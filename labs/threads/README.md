# threads

Sezione 2.3 del programma. Teoria ed esercizi: [`docs/content/corso/2-3.md`](../../docs/content/corso/2-3.md).

| Programma | Che cosa mostra |
|---|---|
| [`threads`](threads.c) | somma in parallelo, variabili per thread |
| [`race`](race.c) | incrementi persi senza sincronizzazione |
| [`cost`](cost.c) | creare un processo e creare un thread: i tempi |
| [`exit`](exit.c) | `main` termina prima degli altri thread |
| [`sort`](sort.c) | un inserimento ordinato per ogni thread |
| [`search`](search.c) | ricerca in parallelo con contatori per thread |
| [`interference`](interference.c) | un thread scrive nello stack di un altro |
| [`windows/create-thread`](windows/create-thread.c) | `CreateThread` e codice di uscita |
| [`windows/sort`](windows/sort.c) | lo stesso ordinamento con `CreateThread` |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/threads/threads && build/labs/threads/threads`.
`make windows` compila quelli per Windows.
