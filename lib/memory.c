#include "memory.h"

#include <stddef.h>

// --8<-- [start:place]
int place(int hole[], int n, int size, fit_t fit, int *last) {
    int chosen = -1;
    for (int k = 0; k < n; k++) {
        int i = fit == NEXT_FIT ? (*last + k) % n : k;
        if (hole[i] < size) {
            continue;
        }
        if (chosen < 0 || (fit == BEST_FIT && hole[i] < hole[chosen]) ||
            (fit == WORST_FIT && hole[i] > hole[chosen])) {
            chosen = i;
        }
        if (fit == FIRST_FIT || fit == NEXT_FIT) {
            break; // the first one is enough
        }
    }
    if (chosen >= 0) {
        hole[chosen] -= size;
        *last = chosen;
    }
    return chosen;
}

// --8<-- [end:place]

// --8<-- [start:translate]
long translate(long logical, long page_size, const int frame_of[], int pages) {
    long page = logical / page_size, offset = logical % page_size;
    if (logical < 0 || page >= pages) {
        return -2;
    }
    if (frame_of[page] == NO_FRAME) {
        return -1;
    }
    return frame_of[page] * page_size + offset;
}

// --8<-- [end:translate]

// --8<-- [start:faults]
int page_faults(const int ref[], int n, int frames, replacement_t policy, int fault[]) {
    struct {
        int page, loaded, used, bit;
    } f[MAX_FRAMES];

    int count = 0, busy = 0, hand = 0;

    if (frames < 1 || frames > MAX_FRAMES) {
        return -1;
    }
    for (int t = 0; t < n; t++) {
        int hit = 0;
        while (hit < busy && f[hit].page != ref[t]) {
            hit++;
        }
        if (fault) {
            fault[t] = hit == busy;
        }
        if (hit < busy) { // already in memory: the hardware only marks it as used
            f[hit].used = t;
            f[hit].bit = 1;
            continue;
        }
        count++;
        int victim = 0;
        if (busy < frames) {
            victim = busy++; // there is still a free frame
            hand = busy % frames;
        } else if (policy == PR_CLOCK) {
            while (f[hand].bit) {
                // second chance
                f[hand].bit = 0;
                hand = (hand + 1) % frames;
            }
            victim = hand;
            hand = (hand + 1) % frames;
        } else {
            int best =
                -1; // how good a victim is: oldest load, oldest use, or most distant next use
            for (int i = 0; i < frames; i++) {
                int score = policy == PR_FIFO ? t - f[i].loaded : t - f[i].used;
                if (policy == PR_OPT) {
                    for (score = t + 1; score < n && ref[score] != f[i].page;) {
                        score++;
                    }
                }
                if (score > best) {
                    best = score;
                    victim = i;
                }
            }
        }
        f[victim].page = ref[t];
        f[victim].loaded = f[victim].used = t;
        f[victim].bit = 1;
    }
    return count;
}

// --8<-- [end:faults]

double working_set(const int ref[], int n, int window) {
    int total = 0;
    for (int t = 0; t < n; t++) {
        for (int i = t; i >= 0 && i > t - window; i--) {
            int seen = 0; // count each page at its most recent reference only
            for (int j = i + 1; j <= t; j++) {
                seen |= ref[j] == ref[i];
            }
            total += !seen;
        }
    }
    return n ? (double)total / n : 0;
}
