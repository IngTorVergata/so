# c-basics

Sezione 1.2, 1.3 del programma. Teoria ed esercizi: [`docs/content/corso/1-3.md`](../../docs/content/corso/1-3.md).

| Programma | Che cosa mostra |
|---|---|
| [`stdio-buffer`](stdio-buffer.c) | `printf` riempie un buffer, `write` va subito al kernel |
| [`address-space`](address-space.c) | dove finiscono testo, dati, bss, heap e stack |
| [`pointers`](pointers.c) | aritmetica dei puntatori, array e strutture |
| [`environment`](environment.c) | argomenti e variabili d'ambiente |
| [`overflow`](overflow.c) | una copia senza limite sovrascrive il campo vicino |
| [`echo`](echo.c) | la stessa eco con la libreria, con POSIX e con la trap (con `-i` è interattiva) |
| [`printf`](printf.c) | valore di ritorno, formati in un array, formato scelto dall'utente |
| [`scanf`](scanf.c) | valori letti, caratteri lasciati nel buffer, limiti |
| [`arrays`](arrays.c) | byte ed elementi, indici negativi |
| [`hijack`](hijack.c) | un overflow che cambia la funzione eseguita |
| [`aslr`](aslr.c) | gli indirizzi cambiano a ogni avvio |
| [`modules/`](modules/) | tre file sorgente, due ordini per il linker |
| [`linux/nostart`](linux/nostart.c) | un programma senza `main` e senza libreria (Linux, x86-64) |

`make labs` compila ed esegue i programmi UNIX; per uno solo: `make build/labs/c-basics/stdio-buffer && build/labs/c-basics/stdio-buffer`.
