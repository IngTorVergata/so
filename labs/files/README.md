# files

Sezioni 4.2, 4.3 e 4.4 del programma. Teoria ed esercizi: [`docs/content/corso/4-2.md`](../../docs/content/corso/4-2.md).

| Programma | Che cosa mostra |
|---|---|
| [`copy`](copy.c) | `cp` in poche righe |
| [`offsets`](offsets.c) | file pointer condiviso e separato, file con buchi |
| [`redirect`](redirect.c) | redirezione dell'input con `dup2` |
| [`links`](links.c) | hard link, link simbolici e i-node |
| [`permissions`](permissions.c) | `umask`, `chmod` e identità del processo |
| [`lock`](lock.c) | due processi e un lock su un file |
| [`flush-cost`](flush-cost.c) | `write` da sola e con `fsync`: i tempi |
| [`count`](count.c) | conta parole e righe, poi rilegge lo stesso file |
| [`dir-read`](dir-read.c) | le voci di una directory |
| [`tar`](tar.c) | un piccolo archivio con intestazione |
| [`identity`](identity.c) | UID reale ed effettivo, `setuid` |
| [`windows/files`](windows/files.c) | `CreateFile`, `ReadFile`, `WriteFile`, `SetFilePointer` |
| [`windows/acl`](windows/acl.c) | un descrittore di sicurezza costruito a mano |
| [`windows/copy`](windows/copy.c) | copia di un file |
| [`windows/redirect`](windows/redirect.c) | uscita standard su un file |
| [`windows/dir-read`](windows/dir-read.c) | le voci di una directory |
| [`windows/reverse`](windows/reverse.c) | righe scritte in ordine inverso |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/files/copy && build/labs/files/copy`.
`make windows` compila quelli per Windows.
