// Producer and consumer with two semaphores, a mutex for the output, and a wait on several objects
// at once.
#include "../../common-win.h"

// --8<-- [start:sync]
enum { SLOTS = 4, ITEMS = 1000 };

static int slot[SLOTS];
static HANDLE free_slots, full_slots, mutex;

static void say(const char *what) {
    WaitForSingleObject(mutex, INFINITE); // the same call for every kind of object
    puts(what);
    ReleaseMutex(mutex);
}

static DWORD WINAPI producer(LPVOID unused) {
    (void)unused;
    for (int i = 0; i < ITEMS; i++) {
        WaitForSingleObject(free_slots, INFINITE);
        slot[i % SLOTS] = i;
        ReleaseSemaphore(full_slots, 1, NULL);
    }
    say("producer: done");
    return 0;
}

static DWORD WINAPI consumer(LPVOID sum) {
    for (int i = 0; i < ITEMS; i++) {
        WaitForSingleObject(full_slots, INFINITE);
        *(LONG *)sum += slot[i % SLOTS];
        ReleaseSemaphore(free_slots, 1, NULL);
    }
    say("consumer: done");
    return 0;
}

int main(void) {
    LONG sum = 0;
    free_slots = CreateSemaphoreA(NULL, SLOTS, SLOTS, NULL); // initial and maximum value
    full_slots = CreateSemaphoreA(NULL, 0, SLOTS, NULL);
    mutex = CreateMutexA(NULL, FALSE, NULL); // FALSE: nobody owns it at the start
    if (free_slots == NULL || full_slots == NULL || mutex == NULL) {
        die("create");
    }
    HANDLE t[2] = {CreateThread(NULL, 0, producer, NULL, 0, NULL),
                   CreateThread(NULL, 0, consumer, &sum, 0, NULL)};
    WaitForMultipleObjects(2, t, TRUE, INFINITE); // TRUE: all of them; FALSE: at least one
    printf("sum %ld\n", sum);
    expect(sum == 499500, "nothing lost, nothing twice");
}

// --8<-- [end:sync]
