# Come sono fatte le sezioni

Il programma ha nove parti e venti sezioni. La colonna **Laboratori** indica la cartella dei programmi, dentro `labs/`: i
file per UNIX sono nella cartella stessa, quelli per Windows in `windows/`.

Alcune sigle compaiono già nei titoli: **CPU** (*Central Processing Unit*, il processore), **I/O** (*Input/Output*, ingresso
e uscita dei dati), **FIFO** (*First In First Out*, il primo che entra è il primo a uscire). Le altre sono spiegate nella
pagina in cui compaiono e raccolte nel [glossario delle sigle](../reference/sigle.md).

| Sezione | Laboratori | Argomenti |
|---|---|---|
| [1.1 Dal batch al time-sharing](1-1.md) | | multiprogrammazione, quanti, interruzioni, tempo reale |
| [1.2 Kernel e system call](1-2.md) | `c-basics` | modo utente e kernel, trap, standard, buffer di `stdio` |
| [1.3 Ambiente di esecuzione e sicurezza](1-3.md) | `c-basics` | zone di memoria, puntatori, `_start`, buffer overflow |
| [2.1 Processi: stati e rappresentazione](2-1.md) | | stati, swapping, cambio di contesto |
| [2.2 Processi in UNIX e Windows](2-2.md) | `processes` | `fork`, `exec`, `wait`, `CreateProcess` |
| [2.3 Thread](2-3.md) | `threads` | pthread, variabili per thread, corse critiche |
| [3.1 Algoritmi di scheduling](3-1.md) | | dal primo arrivato alle code con feedback; il modello è `lib/sched.c` |
| [3.2 Scheduling in UNIX e Windows](3-2.md) | `scheduling` | nice, classi di tempo reale, affinità |
| [4.1 File, accesso e allocazione](4-1.md) | | contigua, a catena, indicizzata, i-node; il modello è `lib/disk.c` |
| [4.2 I file in UNIX e Windows](4-2.md) | `files` | descrittori, sessioni, redirezione, link |
| [4.3 Cache e schedulazione dell'I/O](4-3.md) | | buffer cache, coerenza, disco; il modello è `lib/disk.c` |
| [4.4 Utenze, permessi e autenticazione](4-4.md) | `files` | permessi, liste di accesso, crittografia, password |
| [5.1 Pipe, FIFO e messaggi](5-1.md) | `pipes-messages` | flussi di byte e code di messaggi |
| [6.1 Dagli indirizzi alla memoria fisica](6-1.md) | | partizioni, paginazione, segmentazione; il modello è `lib/memory.c` |
| [6.2 Memoria virtuale](6-2.md) | | page fault, sostituzione, working set; il modello è `lib/memory.c` |
| [6.3 La memoria in UNIX e Windows](6-3.md) | `memory` | `mmap`, memoria condivisa, `VirtualAlloc` |
| [7.1 Mutua esclusione e semafori](7-1.md) | `synchronization` | Dekker, Peterson, spinlock, semafori; il modello è `lib/mutex.c` |
| [7.2 Sincronizzazione in UNIX e Windows](7-2.md) | `synchronization` | mutex, System V, oggetti di Windows |
| [8.1 Eventi e segnali](8-1.md) | `events` | gestori, maschera, eventi della console, messaggi |
| [9.1 Socket](9-1.md) | `sockets` | server concorrente, datagrammi, Winsock |

!!! note "Programma da 6 e da 9 CFU"
    Le parti 5 (comunicazione) e 9 (servizi di rete) riguardano solo l'esame da 9 crediti formativi universitari (CFU).
    L'esame comprende una prova scritta e una di programmazione in C in laboratorio; regole e date sono sulla
    [pagina del corso](https://francescoquaglia.github.io/TEACHING/SISTEMI-OPERATIVI/CURRENT/index.html).

## Struttura di una pagina

1. **Che cosa serve sapere**: le sezioni da leggere prima e che cosa saprai fare alla fine. Le basi (bit, memoria, registri,
   stack, cache) sono in [Prima di cominciare](prima-di-cominciare.md).
2. **La teoria**: il problema, poi concetti e algoritmi, con diagrammi ed esempi numerici. Le parti segnate
   *Approfondimento* si possono saltare alla prima lettura.
3. **In pratica**: subito dopo la teoria, un programma eseguito [un passo alla volta](dimostrazioni.md). Gli altri frammenti
   di codice, per UNIX e per Windows, vengono dai programmi del repository.
4. **In breve**: le idee da ricordare. Se una non è chiara, conviene tornare indietro prima degli esercizi.
5. **Esercizi**: la soluzione, svolta per passi numerati, si apre con un clic. Quelli numerici si ricontrollano con
   [`so-calc`](../reference/so-calc.md).

!!! note "Convenzioni"
    Il testo è in italiano; i termini tecnici restano in inglese quando è l'uso comune (thread, page fault, deadlock).
    Codice, commenti e uscita dei programmi sono in inglese. Nei frammenti compaiono due funzioni dei laboratori: `die`, che
    stampa l'errore di sistema e termina, ed `expect`, che controlla un risultato.
