# synchronization

Sezione 7.1, 7.2 del programma. Teoria ed esercizi: [`docs/content/corso/7-2.md`](../../docs/content/corso/7-2.md).

| Programma | Che cosa mostra |
|---|---|
| [`spinlock`](spinlock.c) | spinlock con compare-and-swap, e mutex |
| [`producer-consumer`](producer-consumer.c) | semafori System V e memoria condivisa |
| [`readers-writers`](readers-writers.c) | lettori e scrittori con semafori POSIX |
| [`critical-section`](critical-section.c) | un contatore senza e con il mutex |
| [`ring`](ring.c) | un lock per tutto il buffer, o due per ogni posto |
| [`semaphores`](semaphores.c) | semafori POSIX con e senza nome |
| [`windows/spinlock`](windows/spinlock.c) | funzioni Interlocked |
| [`windows/synchronization`](windows/synchronization.c) | semafori, mutex e attesa su più oggetti |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/synchronization/spinlock && build/labs/synchronization/spinlock`.
`make windows` compila quelli per Windows.
