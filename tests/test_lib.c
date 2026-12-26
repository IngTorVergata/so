// The models against results known independently: worked examples of the reference textbooks
// (Stallings, Silberschatz) and small cases solved by hand.
#undef NDEBUG
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../lib/disk.h"
#include "../lib/memory.h"
#include "../lib/mutex.h"
#include "../lib/sched.h"

static void check_sched(sched_policy_t p, int q, const int finish[5]) {
    job_t j[5] = {{0, 3, 0}, {2, 6, 0}, {4, 4, 0}, {6, 5, 0}, {8, 2, 0}};
    assert(schedule(j, 5, p, q, NULL, 0) == 20);
    for (int i = 0; i < 5; i++) {
        assert(j[i].finish == finish[i]);
    }
}

static void sched(void) {
    check_sched(FCFS, 0, (int[]){3, 9, 13, 18, 20});
    check_sched(RR, 1, (int[]){4, 18, 17, 20, 15});
    check_sched(SPN, 0, (int[]){3, 9, 15, 20, 11});
    check_sched(SRTN, 0, (int[]){3, 15, 8, 20, 10});
    check_sched(HRRN, 0, (int[]){3, 9, 13, 20, 15});
    // Feedback, quantum 1 then 2 then 4, by hand: A runs 0, B 1, then A again in the second queue.
    job_t two[2] = {{0, 4, 0}, {0, 2, 0}};
    char g[16];
    assert(schedule(two, 2, FEEDBACK, 1, g, sizeof g) == 6 && !strcmp(g, "ABAABA"));
    job_t idle[1] = {{2, 1, 0}};
    assert(schedule(idle, 1, FCFS, 0, g, sizeof g) == 3 && !strcmp(g, "..A"));
    assert(schedule(idle, 1, RR, 0, NULL, 0) == -1 && schedule(idle, 0, FCFS, 0, NULL, 0) == -1);
    assert(fabs(predict_burst(0.5, 6, 10) - 8) < 1e-12);
}

static void memory(void) {
    int belady[] = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
    assert(page_faults(belady, 12, 3, PR_FIFO, NULL) == 9 &&
           page_faults(belady, 12, 4, PR_FIFO, NULL) == 10);
    int ref[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    assert(page_faults(ref, 20, 3, PR_FIFO, NULL) == 15);
    assert(page_faults(ref, 20, 3, PR_OPT, NULL) == 9);
    assert(page_faults(ref, 20, 3, PR_LRU, NULL) == 12);
    int st[] = {2, 3, 2, 1, 5, 2, 4, 5, 3, 2, 5, 2},
        fault[12]; // 3 of the faults fill the empty frames
    assert(page_faults(st, 12, 3, PR_OPT, NULL) == 3 + 3 &&
           page_faults(st, 12, 3, PR_LRU, NULL) == 3 + 4);
    assert(page_faults(st, 12, 3, PR_FIFO, NULL) == 3 + 6 &&
           page_faults(st, 12, 3, PR_CLOCK, fault) == 3 + 5);
    assert(fault[0] && !fault[2] && page_faults(st, 12, 0, PR_LRU, NULL) == -1);
    for (int f = 1; f < 5; f++) { // LRU is a stack algorithm: more frames never hurt
        assert(page_faults(belady, 12, f + 1, PR_LRU, NULL) <=
               page_faults(belady, 12, f, PR_LRU, NULL));
    }
    assert(working_set((int[]){1, 1, 2}, 3, 2) == 4.0 / 3);

    int fit[4][5] = {{100, 500, 200, 300, 600},
                     {100, 500, 200, 300, 600},
                     {100, 500, 200, 300, 600},
                     {100, 500, 200, 300, 600}};
    int want[4][4] = {{1, 4, 1, -1}, {1, 4, 4, -1}, {3, 1, 2, 4}, {4, 1, 4, -1}},
        size[4] = {212, 417, 112, 426};
    for (int p = FIRST_FIT; p <= WORST_FIT; p++) {
        for (int i = 0, last = 0; i < 4; i++) {
            assert(place(fit[p], 5, size[i], (fit_t)p, &last) == want[p][i]);
        }
    }

    int table[] = {5, NO_FRAME, 2};
    assert(translate(2 * 1024 + 7, 1024, table, 3) == 2 * 1024 + 7 &&
           translate(3, 1024, table, 3) == 5 * 1024 + 3);
    assert(translate(1024, 1024, table, 3) == -1 && translate(3 * 1024, 1024, table, 3) == -2);
}

static void disk(void) {
    int t[] = {55, 58, 39, 18, 90, 160, 150, 38, 184}, order[9];
    assert(disk_schedule(t, 9, 100, DISK_FCFS, order) == 498);
    assert(disk_schedule(t, 9, 100, DISK_SSTF, order) == 248 && order[0] == 90 && order[8] == 184);
    assert(disk_schedule(t, 9, 100, DISK_SCAN, order) == 250 && order[0] == 150 && order[8] == 18);
    assert(disk_schedule(t, 9, 100, DISK_CSCAN, order) == 322 && order[3] == 18 && order[8] == 90);
    assert(inode_max_blocks(10, 128) == 2113674); // 10 + 128 + 128^2 + 128^3
    assert(inode_level(9, 10, 128) == 0 && inode_level(10, 10, 128) == 1 &&
           inode_level(138, 10, 128) == 2);
    assert(inode_level(2113673, 10, 128) == 3 && inode_level(2113674, 10, 128) == -1);
    assert(fabs(disk_access_ms(3, 0.1, 10, 6000, 512, 5120) - (4 + 5 + 1)) < 1e-9);
}

static void mutex(void) {
    verdict_t v[PROTOCOLS];
    for (int p = 0; p < PROTOCOLS; p++) {
        v[p] = explore((protocol_t)p);
    }
    assert(!v[TURN].violation && !v[TURN].deadlock && v[TURN].lockout);
    assert(v[CHECK_THEN_SET].violation);
    assert(!v[SET_THEN_CHECK].violation && v[SET_THEN_CHECK].deadlock);
    assert(!v[BACK_OFF].violation && !v[BACK_OFF].deadlock); // only starvation is left
    for (int p = DEKKER; p <= PETERSON; p++) {
        assert(!v[p].violation && !v[p].deadlock && !v[p].lockout);
    }
}

int main(void) {
    sched();
    memory();
    disk();
    mutex();
    puts("models: ok");
}
