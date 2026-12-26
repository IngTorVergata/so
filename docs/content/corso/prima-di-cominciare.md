# Prima di cominciare

Questa pagina raccoglie le idee che il resto del corso dà per note: come sono fatti i numeri dentro un computer, dove
stanno i dati, che cosa fa il processore mentre esegue una funzione. Non serve sapere altro. Se una parte ti è già
familiare, prova la domanda che la chiude e passa alla successiva.

## Bit, byte e indirizzi

Un **bit** vale 0 oppure 1. Otto bit formano un **byte**, che può assumere $2^8 = 256$ valori diversi, da 0 a 255.

La memoria è una lunga fila di byte numerati. Il numero di un byte è il suo **indirizzo**. Un dato più grande di un byte
ne occupa diversi di seguito, e il suo indirizzo è quello del primo. Un `int`, che di solito occupa 4 byte, messo
all'indirizzo 1000 usa i byte 1000, 1001, 1002 e 1003.

```d2
grid-rows: 2
grid-columns: 6
grid-gap: 3
a0: "1000"
a1: "1001"
a2: "1002"
a3: "1003"
a4: "1004"
a5: "1005"
v0: "int x"
v1: "int x"
v2: "int x"
v3: "int x"
v4: "char c"
v5: "libero"
a0.class: soft
a1.class: soft
a2.class: soft
a3.class: soft
a4.class: soft
a5.class: soft
v0.class: accent
v1.class: accent
v2.class: accent
v3.class: accent
v5.class: muted
```

Gli indirizzi si scrivono quasi sempre in **esadecimale**, cioè in base 16, con le cifre da 0 a 9 e poi da `a` a `f`. Il
prefisso `0x` lo segnala. Una cifra esadecimale corrisponde esattamente a 4 bit, quindi due cifre descrivono un byte:
`0xff` è 255 e `0x10` è 16.

Le quantità di memoria crescono per potenze di due: 1 KB sono $2^{10} = 1024$ byte, 1 MB è $2^{20}$ byte, 1 GB è $2^{30}$.

```ask
? Quanti byte diversi si possono indicare con un indirizzo di 16 bit?
- 16
- 256
+ 65 536
Ogni bit in più raddoppia le combinazioni: con 16 bit sono $2^{16} = 65\,536$. Con 32 bit si arriva a 4 GB.
```

## Un puntatore è un indirizzo messo in una variabile

In C una variabile può contenere un numero, un carattere, oppure l'indirizzo di un altro dato. In questo caso si chiama
**puntatore**.

```c
int x = 7;     // un intero: supponiamo stia all'indirizzo 1000
int *p = &x;   // &x è l'indirizzo di x: p contiene 1000
*p = 9;        // *p è il dato che si trova lì: ora x vale 9
```

`&` si legge «l'indirizzo di», `*` davanti a un puntatore «ciò che si trova a quell'indirizzo». `NULL` è un valore speciale
che vuol dire «nessun indirizzo».

Serve quando una funzione deve modificare un dato di chi la chiama. In C gli argomenti si **copiano**: se la funzione riceve
`x`, lavora su una copia; se riceve `&x`, sa dove si trova l'originale.

## Il processore

Il processore, o **CPU** (*Central Processing Unit*), ripete sempre lo stesso ciclo: prende un'istruzione dalla memoria, la
esegue, passa alla successiva. Le istruzioni sono molto semplici: copiare un valore, sommare due numeri, saltare a un altro
punto del programma.

Per lavorare usa i **registri**, poche decine di celle dentro il processore stesso, ciascuna di 8 byte nei computer di oggi.
Le operazioni si fanno lì: per aumentare una variabile il processore la copia in un registro, somma 1, e la ricopia in
memoria. Sono **tre** istruzioni, anche se in C si scrive solo `x++`. Questo dettaglio tornerà spesso.

Due registri hanno un compito particolare:

- il **program counter** contiene l'indirizzo della prossima istruzione;
- lo **stack pointer** contiene l'indirizzo della cima dello stack, che vediamo subito.

L'insieme dei valori nei registri dice a che punto si trova il programma. Se qualcuno li salva e più tardi li rimette al
loro posto, il programma riprende come se non fosse successo nulla. È il trucco con cui un sistema operativo fa avanzare
molti programmi con un solo processore.

## Una funzione che ne chiama un'altra: lo stack

Quando `main` chiama `area`, il processore deve ricordare tre cose: gli argomenti, le variabili locali di `area` e il punto
di `main` da cui ripartire dopo. Quest'ultimo è l'**indirizzo di ritorno**.

Tutto questo sta nello **stack** (pila), una zona di memoria usata come una pila di piatti: si aggiunge e si toglie solo
dalla cima. Ogni chiamata aggiunge un blocco, il **frame** della funzione; il ritorno lo toglie.

```d2
grid-rows: 2
grid-columns: 3
grid-gap: 4
t1: "prima"
t2: "durante area()"
t3: "dopo il ritorno"
s1: "variabili di main"
s2: "variabili di main\n+ indirizzo di ritorno\n+ variabili di area"
s3: "variabili di main"
t1.class: soft
t2.class: soft
t3.class: soft
s2.class: accent
```

Per questo una variabile locale esiste solo mentre la sua funzione è in esecuzione, e una funzione che chiama sé stessa ha
una copia delle variabili per ogni chiamata.

Un dato che deve sopravvivere alla funzione si chiede con `malloc`, che lo prende da un'altra zona, lo **heap**, e si
restituisce con `free`.

```ask
? `f` chiama `g`, che chiama `h`. Quale frame viene tolto per primo?
- quello di `f`
+ quello di `h`
- tutti insieme
L'ultimo entrato è il primo a uscire: `h` finisce per prima e torna a `g`, che poi torna a `f`.
```

## Quanto costa un accesso: la cache

La memoria principale è lenta rispetto al processore. Per non farlo attendere, fra i due c'è la **cache**: una memoria
piccola e veloce che conserva una copia dei dati usati di recente. Funziona perché i programmi tornano spesso sugli stessi
dati e su quelli vicini (è la **località**).

Gli ordini di grandezza aiutano a capire molte scelte del corso:

| Operazione | Tempo indicativo | In proporzione, se un registro costasse 1 secondo |
|---|---|---|
| leggere un registro | 0.3 ns | 1 secondo |
| leggere dalla cache più vicina | 1 ns | 3 secondi |
| leggere dalla memoria | 100 ns | 5 minuti |
| leggere da un disco a stato solido | 100 µs | 4 giorni |
| leggere da un disco magnetico | 10 ms | un anno |

Un millisecondo (ms) è un millesimo di secondo, un microsecondo (µs) un milionesimo, un nanosecondo (ns) un miliardesimo.

La cache ha un effetto da ricordare: se il processore passa a un altro programma, la trova piena di dati che non servono. I
primi accessi sono lenti, finché non si riempie di nuovo.

```ask
? Un programma attende un blocco dal disco magnetico per 10 ms. Quante letture dalla memoria avrebbe potuto fare intanto?
- un centinaio
- mille
+ centomila
10 ms diviso 100 ns fa $10^{-2} / 10^{-7} = 10^5$. È il motivo per cui un sistema operativo non lascia mai il processore fermo
ad aspettare un disco.
```

## Che cosa succede quando si lancia un programma

1. Il sorgente `programma.c` è un testo. Il **compilatore** lo traduce in istruzioni per il processore e produce un file
   **eseguibile**.
2. Quando si scrive `./programma`, il sistema operativo copia (o collega) il contenuto del file in memoria e comincia a
   eseguirlo da un punto stabilito.
3. Un programma in esecuzione si chiama **processo**. Lo stesso programma, lanciato due volte, dà due processi, ognuno con i
   propri dati.

I comandi si scrivono nel **terminale**. Un programma ha tre canali già aperti: l'ingresso (di solito la tastiera), l'uscita
e l'uscita degli errori (di solito lo schermo).

## In breve

- La memoria è una fila di byte numerati; un puntatore è una variabile che contiene uno di quei numeri.
- Il processore calcola nei registri: `x++` sono tre istruzioni, non una.
- Ogni chiamata di funzione aggiunge un frame allo stack, con le variabili locali e l'indirizzo di ritorno.
- Cache, memoria e disco differiscono di molti ordini di grandezza: quasi tutte le scelte di un sistema operativo nascono da
  qui.

Ora puoi iniziare dalla sezione [1.1](1-1.md).
