# so-calc: la calcolatrice

`so-calc` porta gli algoritmi del corso nel terminale, per ricontrollare gli esercizi. Se un argomento manca o non è
valido, il programma segnala l'errore e mostra l'uso corretto. L'aiuto è in inglese; le sigle sono sciolte nelle sezioni
indicate più sotto e nel [glossario](sigle.md).

```sh
make build/so-calc
build/so-calc sched rr 2 0:7 2:4 4:1 5:4
```

```text
usage: so-calc COMMAND ARGUMENTS
  sched     fcfs|spn|srtn|hrrn ARRIVAL:BURST...             CPU scheduling
  sched     rr|feedback QUANTUM ARRIVAL:BURST...            the same, with time slices
  pages     fifo|lru|opt|clock FRAMES PAGE...               page replacement
  fit       first|next|best|worst HOLE,HOLE,... SIZE...     dynamic partitions
  address   ADDRESS PAGE_SIZE                               page number and offset
  eat       MEMORY FAULT_TIME FREQUENCY                     effective access time
  disk      fcfs|sstf|scan|cscan HEAD TRACK...              disk scheduling
  disk-time STARTUP PER_TRACK TRACKS RPM BYTES TRACK_BYTES  access time, in ms
  inode     BLOCK_SIZE ADDRESS_SIZE DIRECT [OFFSET]         largest file, reads needed
  mutex                                                     every interleaving of the software protocols
```

## Esempi

| Comando | Risultato | Sezione |
|---|---|---|
| `so-calc sched rr 2 0:7 2:4 4:1 5:4` | turnaround medio 9.00, attesa media 5.00 | [3.1](../corso/3-1.md) |
| `so-calc sched feedback 1 0:7 2:4 4:1 5:4` | turnaround medio 9.75, attesa media 5.75 | [3.1](../corso/3-1.md) |
| `so-calc inode 1024 4 10 300000` | 3 letture | [4.1](../corso/4-1.md) |
| `so-calc disk scan 70 95 20 110 65 150 40 72` | 210 tracce | [4.3](../corso/4-3.md) |
| `so-calc disk-time 3 0.1 100 7200 4096 512000` | 17.233 ms | [4.3](../corso/4-3.md) |
| `so-calc fit worst 120,400,250,90,300 230 110 240 280` | l'ultima richiesta attende | [6.1](../corso/6-1.md) |
| `so-calc address 10500 4096` | pagina 2, offset 2308 | [6.1](../corso/6-1.md) |
| `so-calc pages lru 3 4 1 2 4 3 1 4 5 2 4 1 5` | 9 fault | [6.2](../corso/6-2.md) |
| `so-calc eat 0.1 8000 0.00001` | 0.18: 1.80 volte la sola memoria | [6.2](../corso/6-2.md) |

`sched` riceve i processi come `arrivo:burst` e li chiama A, B, C nell'ordine; l'ultima riga è il diagramma dell'uso della
CPU (*Central Processing Unit*, il processore), una lettera per unità di tempo. In `pages` l'asterisco segna i page fault.

## Provare tutti gli ordini

`so-calc mutex` esplora ogni alternanza possibile di due thread nei protocolli della [sezione 7.1](../corso/7-1.md), e dice
se possono entrare insieme, bloccarsi, o attendere chi non è interessato:

```text
protocol        states  both inside  deadlock  waits for who does not enter
turn                12  no           no        yes
check-then-set      15  yes          no        no
set-then-check       8  no           yes       no
back-off            14  no           no        no
dekker              74  no           no        no
peterson            32  no           no        no
```

!!! note "Convenzioni negli esercizi"
    Testi diversi risolvono in modo diverso i casi di parità. Qui: a pari merito vince chi è arrivato prima; un processo che
    arriva mentre un altro esaurisce il quanto entra in coda per primo; SCAN e C-SCAN partono in salita e invertono
    all'ultima richiesta; i fault iniziali, a memoria vuota, sono contati.
