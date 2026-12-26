// A program without the standard environment: no main, no library. Linux on x86-64 only.
// Compiled with -nostdlib -static.

// --8<-- [start:nostart]
static long trap(long number, long a, long b, long c) {
    long result;
    __asm__ volatile("syscall"
                     : "=a"(result)
                     : "a"(number), "D"(a), "S"(b), "d"(c)
                     : "rcx", "r11", "memory");
    return result;
}

_Noreturn void _start(void) { // the very first instruction of the process
    static const char text[] = "hello without main\n";
    trap(1, 1, (long)text, sizeof text - 1); // 1 is write
    trap(60, 0, 0, 0);                       // 60 is exit
    for (;;) {                               // never reached; returning would jump nowhere
    }
}

// --8<-- [end:nostart]
