// Part 6 - placement in dynamic partitions, address translation and page replacement.
#pragma once

typedef enum { FIRST_FIT, NEXT_FIT, BEST_FIT, WORST_FIT } fit_t;

typedef enum { PR_FIFO, PR_LRU, PR_OPT, PR_CLOCK } replacement_t;

#define MAX_FRAMES 32
#define NO_FRAME (-1)

// Takes `size` from one of the n holes and returns its index, or -1 if none is large enough.
// `*last` is the hole used the previous time: NEXT_FIT starts from there (the other policies only
// update it).
int place(int hole[], int n, int size, fit_t fit, int *last);

// Physical address of `logical`, given the frame of every page (NO_FRAME: not in memory). -1 is a
// page fault, -2 an address outside the table.
long translate(long logical, long page_size, const int frame_of[], int pages);

// Page faults of the reference string `ref` with `frames` frames, initially empty. fault[i] (may be
// NULL) tells whether reference i was a fault. Returns -1 if `frames` is out of range.
int page_faults(const int ref[], int n, int frames, replacement_t policy, int fault[]);

// Mean number of different pages in the last `window` references: the size of the working set.
double working_set(const int ref[], int n, int window);
