#include "sched.h"

#include <stddef.h>

#define LEVELS 8 // queues of the FEEDBACK policy

typedef struct {
    int left;   // CPU time still needed
    int since;  // when it entered the ready queue, as a sequence number: smaller is first
    int level;  // queue of the FEEDBACK policy, 0 is the highest priority
    int queued; // in the ready queue
} state_t;

// --8<-- [start:pick]
// Does ready job `a` go before ready job `b` at time `now`? Ties go to who has been in the queue
// longer.
static int before(const job_t job[], const state_t st[], int a, int b, sched_policy_t policy,
                  int now) {
    double ka = 0, kb = 0; // the smallest key wins
    switch (policy) {
    case FCFS:
    case RR:
        break; // only the order of the queue counts
    case SPN:
        ka = job[a].burst;
        kb = job[b].burst;
        break;
    case SRTN:
        ka = st[a].left;
        kb = st[b].left;
        break;
    case HRRN: // response ratio (waiting + service) / service: the largest wins
        ka = -(double)(now - job[a].arrival) / job[a].burst;
        kb = -(double)(now - job[b].arrival) / job[b].burst;
        break;
    case FEEDBACK:
        ka = st[a].level;
        kb = st[b].level;
        break;
    }
    return ka != kb ? ka < kb : st[a].since < st[b].since;
}

// --8<-- [end:pick]

// --8<-- [start:schedule]
int schedule(job_t job[], int n, sched_policy_t policy, int quantum, char *gantt, int cap) {
    state_t st[MAX_JOBS];
    int done = 0, running = -1, used = 0, seq = 0, now = 0;

    if (n < 1 || n > MAX_JOBS || ((policy == RR || policy == FEEDBACK) && quantum < 1)) {
        return -1;
    }
    for (int i = 0; i < n; i++) {
        if (job[i].burst < 1 || job[i].arrival < 0) {
            return -1;
        }
        st[i] = (state_t){.left = job[i].burst};
    }
    for (; done < n; now++) {
        // 1. Jobs that arrive now join the queue, before a job whose quantum ends at this same
        // instant.
        for (int i = 0; i < n; i++) {
            if (job[i].arrival == now) {
                st[i].queued = 1;
                st[i].since = seq++;
            }
        }

        // 2. Preemption: end of the quantum, or (SRTN) a ready job with less work left.
        if (running >= 0) {
            int out = 0;
            if (policy == RR) {
                out = used == quantum;
            }
            if (policy == FEEDBACK) {
                out = used == quantum << st[running].level;
            }
            if (policy == SRTN) {
                for (int i = 0; i < n; i++) {
                    out |= st[i].queued && st[i].left < st[running].left;
                }
            }
            if (out) {
                if (policy == FEEDBACK && st[running].level < LEVELS - 1) {
                    st[running].level++;
                }
                st[running].queued = 1;
                st[running].since = seq++;
                running = -1;
            }
        }
        // 3. Dispatch: if the CPU is free, the first job of the queue according to the policy.
        if (running < 0) {
            for (int i = 0; i < n; i++) {
                if (st[i].queued && (running < 0 || before(job, st, i, running, policy, now))) {
                    running = i;
                }
            }
            if (running >= 0) {
                st[running].queued = 0;
            }
            used = 0;
        }
        // 4. One unit of time goes by.
        if (gantt && now < cap - 1) {
            gantt[now] = running < 0 ? '.' : (char)('A' + running);
        }
        if (running >= 0) {
            used++;
            if (--st[running].left == 0) {
                job[running].finish = now + 1;
                done++;
                running = -1;
            }
        }
    }
    if (gantt && cap > 0) {
        gantt[now < cap ? now : cap - 1] = 0;
    }
    return now;
}

// --8<-- [end:schedule]

double predict_burst(double alpha, double last_burst, double last_prediction) {
    return alpha * last_burst + (1 - alpha) * last_prediction;
}
