# processes

Sezione 2.2 del programma. Teoria ed esercizi: [`docs/content/corso/2-2.md`](../../docs/content/corso/2-2.md).

| Programma | Che cosa mostra |
|---|---|
| [`fork-wait`](fork-wait.c) | `fork`, `waitpid` e codice di uscita |
| [`fork-count`](fork-count.c) | tre `fork` di fila creano otto processi |
| [`shell`](shell.c) | il nucleo di una shell (con `-i` è interattiva) |
| [`zombie`](zombie.c) | un figlio terminato resta zombie fino alla `wait` |
| [`orphan`](orphan.c) | un figlio rimasto senza padre viene adottato |
| [`fork-shapes`](fork-shapes.c) | una catena e un ventaglio di processi |
| [`exec`](exec.c) | `execve` con argomenti e ambiente scelti |
| [`strtok`](strtok.c) | una riga divisa in parole |
| [`windows/create-process`](windows/create-process.c) | `CreateProcess` e attesa sull'handle |
| [`windows/environment`](windows/environment.c) | un ambiente nuovo per il figlio |
| [`windows/terminate`](windows/terminate.c) | `TerminateProcess` e codice di uscita |
| [`windows/unicode`](windows/unicode.c) | `char`, `wchar_t` e `TCHAR` |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/processes/fork-wait && build/labs/processes/fork-wait`.
`make windows` compila quelli per Windows.
