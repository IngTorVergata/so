# so

**Sistemi Operativi, una system call alla volta, in C.** Il repository segue il
[corso](https://francescoquaglia.github.io/TEACHING/SISTEMI-OPERATIVI/CURRENT/index.html) di Ingegneria Informatica a
Tor Vergata (prof. Francesco Quaglia, 9 CFU, crediti formativi universitari). A ogni sezione corrisponde una pagina:
spiega l'idea, mostra i programmi che la usano in UNIX e in Windows, e si chiude con esercizi svolti.

!!! warning "Progetto di studio indipendente"
    Non è materiale ufficiale del corso e non ha legami con l'università né con il docente. Le note sono scritte da
    zero; i testi di riferimento restano quelli indicati dal corso. Nel dubbio, vale sempre il materiale del docente.

## Come funziona

```d2
direction: down
capire: "1 · Capire\nil problema e la teoria\ndiagrammi · esempi"
eseguire: "2 · Eseguire\nun programma in C breve\nUNIX e Windows"
verificare: "3 · Verificare\nesercizi svolti\ncalcolatrice so-calc"
capire -> eseguire -> verificare
verificare -> capire: sezione successiva { style.stroke-dash: 3 }
capire.class: accent
```

1. **Capire.** Ogni [pagina di sezione](corso/index.md) parte dal problema e arriva alla soluzione adottata dai sistemi
   reali.
2. **Eseguire.** Il codice mostrato è preso direttamente dal repository. Ogni programma controlla da solo i propri
   risultati, e fallisce se non sono quelli attesi.
3. **Verificare.** Gli esercizi numerici si ricontrollano con la [calcolatrice](reference/so-calc.md).

## Da dove cominciare

<div class="grid cards" markdown>

- **Devi preparare l'esame?** La [calcolatrice `so-calc`](reference/so-calc.md) risolve dal terminale gli esercizi
  tipici: scheduling, sostituzione delle pagine, partizioni, disco, i-node.
- **Cerchi la teoria?** Comincia da [Prima di cominciare](corso/prima-di-cominciare.md), poi la [sezione 1.1](corso/1-1.md),
  o sfoglia l'[indice del corso](corso/index.md).
- **Vuoi eseguire qualcosa?** [Prepara il compilatore](getting-started/index.md) e lancia `make labs`.
- **Ti interessa il codice?** Leggi com'è organizzata l'[architettura](reference/architecture.md).

</div>
