# Le dimostrazioni passo per passo

Durante il corso il docente alterna le slide all'esecuzione di piccoli programmi. Qui è lo stesso: dopo la teoria, i
riquadri **In pratica** eseguono un esempio un passo alla volta.

A ogni passo si vedono:

- la **riga di codice** in esecuzione, evidenziata;
- lo **stato** di processi, thread e variabili in quel momento; ciò che è appena cambiato ha il bordo blu;
- la **spiegazione** di ciò che è successo;
- il **terminale**, con quanto è stato stampato fino a lì.

In molti passi c'è prima una **domanda**. Prova a rispondere: sbagliare una previsione e scoprire perché aiuta a ricordare
più che leggere subito la spiegazione. Con «Mostra» si va avanti senza rispondere. Ci si sposta anche con la barra dei
passi, o con le frecce sinistra e destra quando i comandi sono selezionati.

Le uscite sono quelle vere dei programmi. I numeri che cambiano a ogni esecuzione, come gli identificatori dei processi o
i tempi, saranno diversi sul tuo computer. Il comando per rifare la prova è in fondo a ogni riquadro.

## Prova tu

In questi riquadri i valori li scegli tu, e il risultato cambia subito.

| Riquadro | Che cosa si può cambiare |
|---|---|
| [2.3 · Incrementi che spariscono](2-3.md#in-pratica-incrementi-che-spariscono) | l'ordine in cui due thread eseguono i loro passi, con e senza mutex |
| [3.1 · Un turno alla volta](3-1.md#in-pratica-un-turno-alla-volta) | algoritmo di scheduling, quanto e durata dei burst |
| [4.3 · La testina come un ascensore](4-3.md#in-pratica-la-testina-come-un-ascensore) | algoritmo, posizione della testina e richieste |
| [6.2 · LRU pagina per pagina](6-2.md#in-pratica-lru-pagina-per-pagina) | algoritmo, numero di frame e riferimenti |
| [7.1 · Un buffer da quattro posti](7-1.md#in-pratica-un-buffer-da-quattro-posti) | chi lavora fra produttore e consumatore |

Altre due dimostrazioni usano il calcolatore [`so-calc`](../reference/so-calc.md):
[4.1 · Dal byte al blocco](4-1.md#in-pratica-dal-byte-al-blocco) e
[6.1 · Spazio libero, ma inutile](6-1.md#in-pratica-spazio-libero-ma-inutile).

## Tutti gli esempi del docente

Ogni esempio del corso, cartella per cartella, con il punto in cui l'argomento è trattato qui. I nostri programmi sono
riscritti da zero, più brevi e con un controllo finale del risultato; gli originali si scaricano, già formattati, con
`make materiale`. I programmi per Windows sono nelle pagine con il codice commentato, ma senza la dimostrazione passo per
passo.

### C-BASICS

| Esempio | Dove |
|---|---|
| `array-test` | [1.3 · Oltre la fine di un array](1-3.md#in-pratica-oltre-la-fine-di-un-array) |
| `pointer-aritmetic` | [1.3 · Puntatori](1-3.md#puntatori)<br>[1.3 · Oltre la fine di un array](1-3.md#in-pratica-oltre-la-fine-di-un-array) |
| `struct-example`, `scanf-with-modifiers` | [1.2 · Che cosa lascia indietro scanf](1-2.md#in-pratica-che-cosa-lascia-indietro-scanf) |
| `printf-test`, `parametric-printf`, `dynamic-printf` | [1.2 · Tre formati in un array](1-2.md#in-pratica-tre-formati-in-un-array) |
| `fflush-example` | [1.2 · Chi arriva prima al kernel](1-2.md#in-pratica-chi-arriva-prima-al-kernel) |
| `C-terminal-echo`, `Posix-terminal-echo`, `asm-terminal-echo` | [1.2 · Quanto costa un'eco](1-2.md#in-pratica-quanto-costa-uneco) |
| `environment` | [1.3 · L'ambiente di esecuzione](1-3.md#lambiente-di-esecuzione)<br>[2.2 · Un ambiente su misura](2-2.md#in-pratica-un-ambiente-su-misura) |
| `start`, `busy-loop` | [1.3 · L'ambiente di esecuzione](1-3.md#lambiente-di-esecuzione) |
| `objects-vs-executables/moduleA`, `objects-vs-executables/moduleB`, `simple-function` | [1.3 · Due moduli, due ordini](1-3.md#in-pratica-due-moduli-due-ordini) |
| `basic-buffer-overflow` | [1.3 · Un byte di troppo](1-3.md#in-pratica-un-byte-di-troppo) |
| `buffer-overflow/exploit`, `buffer-overflow/print-string` | [1.3 · Un ingresso che contiene un indirizzo](1-3.md#in-pratica-un-ingresso-che-contiene-un-indirizzo)<br>[1.3 · Indirizzi che cambiano](1-3.md#in-pratica-indirizzi-che-cambiano) |
| `get-secret` | [1.3 · Un segreto stampato per errore](1-3.md#in-pratica-un-segreto-stampato-per-errore) |

### PROCESSES-AND-THREADS/UNIX

| Esempio | Dove |
|---|---|
| `fork-example`, `fork-wait-example` | [2.2 · Due processi, due copie](2-2.md#in-pratica-due-processi-due-copie) |
| `fork-ppid-example` | [2.2 · Un figlio resta orfano](2-2.md#in-pratica-un-figlio-resta-orfano) |
| `cascade-fork`, `cascade-fork-V1` | [2.2 · Una catena di processi](2-2.md#in-pratica-una-catena-di-processi) |
| `iterative-fork` | [2.2 · Un ventaglio di processi](2-2.md#in-pratica-un-ventaglio-di-processi) |
| `ls-exec`, `environment` | [2.2 · Un ambiente su misura](2-2.md#in-pratica-un-ambiente-su-misura) |
| `strtok-example-usage` | [2.2 · La stringa fatta a pezzi](2-2.md#in-pratica-la-stringa-fatta-a-pezzi) |
| `mini-shell`, `mini-shell-V1` | [2.2 · In pratica: una shell](2-2.md#in-pratica-una-shell) |
| `threads-performance` | [2.3 · Quanto costa crearli](2-3.md#in-pratica-quanto-costa-crearli) |
| `threads-interference` | [2.3 · Una variabile locale che cambia da sola](2-3.md#in-pratica-una-variabile-locale-che-cambia-da-sola) |
| `threads-sort-strings` | [2.3 · Un thread legge, un altro ordina](2-3.md#in-pratica-un-thread-legge-un-altro-ordina) |
| `multi-thread-search/multi-thread-search` | [2.3 · Ognuno conta per sé](2-3.md#in-pratica-ognuno-conta-per-se) |
| `thread-exit` | [2.3 · Main finisce per primo](2-3.md#in-pratica-main-finisce-per-primo) |

### PROCESSES-AND-THREADS/WINDOWS

| Esempio | Dove |
|---|---|
| `echoing-process` | [2.2 · Windows](2-2.md#windows) |
| `environment`, `process-termination-request` | [2.2 · L'ambiente e la fine di un altro processo](2-2.md#lambiente-e-la-fine-di-un-altro-processo) |
| `ascii-vs-unicode` | [2.2 · ASCII e Unicode](2-2.md#ascii-e-unicode) |
| `win-threads-basic`, `thread-local-storage`, `thread-sort-strings` | [2.3 · Thread in Windows](2-3.md#thread-in-windows) |

### CPU-SCHEDULING/UNIX

| Esempio | Dove |
|---|---|
| `set-priority-example` | [3.2 · Essere gentili è irreversibile](3-2.md#in-pratica-essere-gentili-e-irreversibile) |
| `busy-loop`, `busy-loop-sleep`, `multiple-busy-loops` | [3.2 · Usare la CPU o dormire](3-2.md#in-pratica-usare-la-cpu-o-dormire) |

### CPU-SCHEDULING/WINDOWS

| Esempio | Dove |
|---|---|
| `processes-priorities`, `processor-affinity` | [3.2 · Windows](3-2.md#windows) |

### VIRTUAL-FILE-SYSTEM/UNIX

| Esempio | Dove |
|---|---|
| `copy-command/copy` | [4.2 · Copiare un file](4-2.md#copiare-un-file) |
| `analyser/analyser` | [4.2 · Contare le parole due volte](4-2.md#in-pratica-contare-le-parole-due-volte) |
| `analyser/redirector`, `analyser/writer` | [4.2 · Sort < file](4-2.md#in-pratica-sort-file) |
| `dir-read/dir-read` | [4.2 · Che cosa contiene una directory](4-2.md#in-pratica-che-cosa-contiene-una-directory) |
| `mini-tar/mini-tar`, `mini-tar/list`, `mini-tar/extract` | [4.2 · Scrivere l'intestazione alla fine](4-2.md#in-pratica-scrivere-lintestazione-alla-fine) |
| `file-locking/basic-lock-example`, `file-locking/lock-example`, `file-locking/writer` | [4.2 · Due processi, un file](4-2.md#in-pratica-due-processi-un-file) |
| `file-flush/flush-cost` | [4.3 · Il prezzo della sicurezza](4-3.md#in-pratica-il-prezzo-della-sicurezza) |
| `creat/creat` | [4.4 · Permessi chiesti e ottenuti](4-4.md#in-pratica-permessi-chiesti-e-ottenuti) |
| `user-id/get-set-uid` | [4.4 · Diventare qualcun altro](4-4.md#in-pratica-diventare-qualcun-altro) |
| `ACL/Makefile` | [4.4 · Liste di controllo degli accessi](4-4.md#liste-di-controllo-degli-accessi) |

### VIRTUAL-FILE-SYSTEM/WINDOWS

| Esempio | Dove |
|---|---|
| `copy-command/copy`, `channel-redirect/channel-redirect`, `dir-read/dir-read`, `reverse-file/reverse-file` | [4.2 · Altri programmi per Windows](4-2.md#altri-programmi-per-windows) |
| `ACL-access/ACL-access` | [4.4 · Windows](4-4.md#windows) |

### PIPES-MESSAGES/UNIX

| Esempio | Dove |
|---|---|
| `baseline-pipe-example/prog` | [5.1 · Contare gli scrittori](5-1.md#in-pratica-contare-gli-scrittori) |
| `shell-with-pipes/shellpipe-unix` | [5.1 · Una shell che capisce \|](5-1.md#in-pratica-una-shell-che-capisce) |
| `FIFO/redirector`, `FIFO/writer` | [5.1 · FIFO: pipe con nome](5-1.md#fifo-pipe-con-nome) |
| `baseline-msg-queue-example/example` | [5.1 · Scegliere il messaggio](5-1.md#in-pratica-scegliere-il-messaggio) |
| `client-server-via-messages/client`, `client-server-via-messages/server` | [5.1 · Un server che risponde a tutti](5-1.md#in-pratica-un-server-che-risponde-a-tutti) |

### PIPES-MESSAGES/WINDOWS

| Esempio | Dove |
|---|---|
| `baseline-pipe-example/pipe-example`, `client-server-named-pipes/client`, `client-server-named-pipes/server`, `shell-with-pipes/shell-pipe` | [5.1 · Pipe in Windows](5-1.md#pipe-in-windows) |
| `client-server-mailslot/client`, `client-server-mailslot/server` | [5.1 · Mailslot in Windows](5-1.md#mailslot-in-windows) |

### MEMORY-MANAGEMENT/UNIX

| Esempio | Dove |
|---|---|
| `mmap/brk-mmap` | [6.3 · Dal malloc al kernel](6-3.md#dal-malloc-al-kernel) |
| `mmap/mmap-basic-example`, `mmap/mmap-performance` | [6.3 · Il primo accesso costa](6-3.md#in-pratica-il-primo-accesso-costa) |
| `mmap/munmap-example` | [6.3 · Togliere una pagina sola](6-3.md#in-pratica-togliere-una-pagina-sola) |
| `mmap/mmap-file-example`, `mmap/mmap-create-file-example` | [6.3 · File in memoria](6-3.md#file-in-memoria) |
| `mmap/mmap-shared-example`, `mmap/non-anonymous` | [6.3 · Una pagina propria e una comune](6-3.md#in-pratica-una-pagina-propria-e-una-comune) |
| `shared-memory/example` | [6.3 · Memoria condivisa](6-3.md#memoria-condivisa) |
| `segments/tls`, `segments/update-var` | [6.1 · Un nome, due indirizzi](6-1.md#in-pratica-un-nome-due-indirizzi) |

### MEMORY-MANAGEMENT/WINDOWS

| Esempio | Dove |
|---|---|
| `mem-reserve-commit`, `virtual-alloc-example`, `file-mapping` | [6.3 · Windows](6-3.md#windows) |

### SYNCHRONIZATION/UNIX

| Esempio | Dove |
|---|---|
| `critical-section/producer-consumer` | [7.1 · Un contatore che non torna](7-1.md#in-pratica-un-contatore-che-non-torna) |
| `semaphores/semaphore-producer-consumer` | [7.1 · Un buffer da quattro posti](7-1.md#in-pratica-un-buffer-da-quattro-posti) |
| `readers-writers-synchronization/readers-writers-syncronization` | [7.1 · Lettori e scrittori](7-1.md#lettori-e-scrittori) |
| `spinlocks/synchronized-producer-consumer-V1`, `pthread-spinlocks-mutexes/pthread-mutex-producer-consumer-V1`, `pthread-spinlocks-mutexes/pthread-mutex-producer-consumer` | [7.2 · Un lock per tutto, o uno per ogni posto](7-2.md#un-lock-per-tutto-o-uno-per-ogni-posto) |
| `spinlocks/synchronized-producer-consumer`, `pthread-spinlocks-mutexes/pthread-spinlocks-producer-consumer` | [7.2 · Due spinlock per posto](7-2.md#in-pratica-due-spinlock-per-posto)<br>[7.2 · Aspettare girando o dormendo](7-2.md#in-pratica-aspettare-girando-o-dormendo) |
| `semaphores/posix-named-semaphore-producer-consumer`, `semaphores/posix-unnamed-semaphore-producer-consumer` | [7.2 · Due semafori con un nome](7-2.md#in-pratica-due-semafori-con-un-nome) |

### SYNCHRONIZATION/WINDOWS

| Esempio | Dove |
|---|---|
| `semaphores/synchronized-producer-consumer` | [7.2 · Windows](7-2.md#windows) |
| `spinlocks/win-spinlock-producer-consumer` | [7.2 · Operazioni atomiche](7-2.md#operazioni-atomiche) |

### EVENTS-AND-SIGNALS/UNIX

| Esempio | Dove |
|---|---|
| `signal-numbers`, `killer` | [8.1 · Chi ha mandato il segnale](8-1.md#in-pratica-chi-ha-mandato-il-segnale) |
| `alarm` | [8.1 · Svegliarsi ogni secondo](8-1.md#in-pratica-svegliarsi-ogni-secondo) |
| `race` | [8.1 · Un aggiornamento a metà](8-1.md#in-pratica-un-aggiornamento-a-meta) |
| `signal-and-threads` | [8.1 · Segnali e thread](8-1.md#in-pratica-segnali-e-thread) |
| `sigaction`, `sigpoll` | [8.1 · Due segnali, una sola consegna](8-1.md#in-pratica-due-segnali-una-sola-consegna) |
| `sigchild` | [8.1 · Nessuno zombie](8-1.md#in-pratica-nessuno-zombie) |
| `exit-value` | [8.1 · Leggere lo status](8-1.md#in-pratica-leggere-lo-status) |
| `sigsevg-trace` | [8.1 · Segmentation fault](8-1.md#segmentation-fault) |

### EVENTS-AND-SIGNALS/WINDOWS

| Esempio | Dove |
|---|---|
| `system-events` | [8.1 · Eventi della console](8-1.md#eventi-della-console) |
| `event-messages` | [8.1 · Messaggi](8-1.md#messaggi) |
| `mini-windows-editor` | [8.1 · Una finestra con dei controlli](8-1.md#una-finestra-con-dei-controlli) |

### SOCKETS/UNIX

| Esempio | Dove |
|---|---|
| `sockets/eServ1T_TCP/tcpServer`, `sockets/eServMT_TCP_2/tcpServer` | [9.1 · Uno alla volta o tutti insieme](9-1.md#in-pratica-uno-alla-volta-o-tutti-insieme) |
| `sockets/eServMT_TCP/tcpServer` | [9.1 · Un figlio per ogni client](9-1.md#in-pratica-un-figlio-per-ogni-client) |
| `sockets/eServ1T_TCP/tcpClient`, `sockets/eServMT_TCP/tcpClient`, `sockets/eServMT_TCP_2/tcpClient` | [9.1 · Un server TCP](9-1.md#un-server-tcp) |
| `sockets/eServ1T_UDP/udpServer`, `sockets/eServ1T_UDP/udpClient` | [9.1 · UDP](9-1.md#udp) |
| `sockets-signals-options/echo-sigpipe-recvtimeout`, `sockets-signals-options/stream-sender` | [9.1 · Il client non parla](9-1.md#in-pratica-il-client-non-parla)<br>[9.1 · Il client se ne va](9-1.md#in-pratica-il-client-se-ne-va) |

### SOCKETS/WINDOWS

| Esempio | Dove |
|---|---|
| `sockets/eServ/tcpServer/tcpServer`, `sockets/eServ1T_TCP/src/tcpServer`, `sockets/eServ1T_TCP/src/tcpClient`, `sockets/eServMT_TCP_2/src/tcpServer`, `sockets/eServMT_TCP_2/src/tcpClient` | [9.1 · Windows](9-1.md#windows) |
