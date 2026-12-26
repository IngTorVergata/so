# Da dove partire

Bastano un compilatore C, `make` e `git`. Non c'è nessuna libreria da scaricare: i programmi usano solo quella standard
e le chiamate del sistema operativo.

=== "Debian / Ubuntu"

    ```sh
    sudo apt install build-essential git
    ```

=== "macOS"

    ```sh
    xcode-select --install
    ```

=== "Windows"

    Installa [MSYS2](https://www.msys2.org), apri il terminale **MSYS2 UCRT64** e scrivi:

    ```sh
    pacman -S --needed git mingw-w64-ucrt-x86_64-gcc
    ```

Poi scarica il progetto:

```sh
git clone https://github.com/IngTorVergata/so.git
cd so
```

e compila ed esegui tutto:

=== "UNIX"

    ```sh
    make test      # i modelli di scheduling, memoria e disco, e la calcolatrice
    make labs      # tutti i laboratori UNIX
    ```

=== "Windows"

    ```sh
    sh scripts/windows.sh      # modelli, calcolatrice e laboratori Windows
    ```

## I comandi

| Comando | Che cosa fa |
|---|---|
| `make build/labs/threads/race` | compila un solo laboratorio, che poi si avvia con `build/labs/threads/race` |
| `make build/so-calc` | compila la [calcolatrice](../reference/so-calc.md) |
| `make format` | mette in ordine tutti i sorgenti con `clang-format` |
| `make windows` | compila i laboratori Windows da un altro sistema, con MinGW |
| `make materiale` | scarica gli esempi del docente e li formatta nello stesso stile, per lo studio personale |
| `make check` | formattazione, test, laboratori UNIX, controllo della struttura |

`make format`, `make materiale` e `make check` richiedono anche `clang-format`; `make check` usa inoltre Python.

!!! tip "Compilare un esempio a mano"
    `gcc -std=gnu11 -Wall -Wextra programma.c -o programma -pthread`. Gli avvisi di `-Wall -Wextra` segnalano molti degli
    errori descritti in queste pagine; `-g -fsanitize=address,undefined` ne trova altri durante l'esecuzione.

!!! note "Linux, macOS e Windows"
    I laboratori UNIX girano sia in Linux sia in macOS. Dove i due sistemi differiscono, per esempio per l'affinità di
    processore, il programma esegue solo la parte disponibile. In Windows si possono provare con WSL (*Windows Subsystem
    for Linux*).
