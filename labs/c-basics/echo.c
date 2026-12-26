// The same echo at three levels: the C library, the POSIX functions, the bare trap instruction.
#include <string.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:trap]
// write(1, text, size) without the library: number of the call and parameters in the registers.
static long trap_write(const char *text, size_t size) {
#if defined __linux__ && defined __x86_64__
    long result;
    __asm__ volatile("syscall"
                     : "=a"(result)
                     : "a"(1L), "D"(1L), "S"(text), "d"(size)
                     : "rcx", "r11", "memory");
    return result;
#elif defined __APPLE__ && defined __aarch64__
    register long x0 __asm__("x0") = 1, x16 __asm__("x16") = 4;
    register const char *x1 __asm__("x1") = text;
    register size_t x2 __asm__("x2") = size;
    __asm__ volatile("svc #0x80" : "+r"(x0) : "r"(x16), "r"(x1), "r"(x2) : "memory", "cc");
    return x0;
#else
    return write(1, text, size);
#endif
}

// --8<-- [end:trap]

// --8<-- [start:echo]
static void library_echo(FILE *in) {
    int c; // int, not char: EOF is not a character
    while ((c = getc(in)) != EOF) {
        putchar(c);
    }
    fflush(stdout);
}

static int posix_echo(int in) {
    char c;
    int calls = 0;
    while (calls++, read(in, &c, 1) == 1) { // one byte, one trap
        write(STDOUT_FILENO, &c, 1);
        calls++;
    }
    return calls;
}

// --8<-- [end:echo]

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "-i") == 0) { // interactive: Ctrl+D ends
        posix_echo(STDIN_FILENO);
        return 0;
    }
    FILE *text = tmpfile();
    if (text == NULL) {
        die("tmpfile");
    }
    fputs("ciao\n", text);
    rewind(text);
    library_echo(text);
    fflush(text);
    lseek(fileno(text), 0, SEEK_SET);
    int calls = posix_echo(fileno(text));
    long n = trap_write("ciao\n", 5);
    printf("read and write, one byte at a time: %d system calls\n", calls);
    expect(calls == 11 && n == 5, "5 reads, 5 writes, the read that finds the end");
}
