// A spinlock with the Interlocked functions.
#include "../../common-win.h"

// --8<-- [start:spin]
static volatile LONG lock_word; // bit 0 set: taken
static LONG counter;

static void lock(void) {
    while (InterlockedBitTestAndSet(&lock_word, 0)) { // returns the old value of the bit
        YieldProcessor();
    }
}

static void unlock(void) {
    InterlockedExchange(&lock_word, 0);
}

// --8<-- [end:spin]

static DWORD WINAPI work(LPVOID unused) {
    (void)unused;
    for (int i = 0; i < 100000; i++) {
        lock();
        counter++;
        unlock();
    }
    return 0;
}

int main(void) {
    HANDLE t[2] = {CreateThread(NULL, 0, work, NULL, 0, NULL),
                   CreateThread(NULL, 0, work, NULL, 0, NULL)};
    WaitForMultipleObjects(2, t, TRUE, INFINITE);
    printf("counter %ld, expected 200000\n", counter);
    expect(counter == 200000, "no lost increments");
}
