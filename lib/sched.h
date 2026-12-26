// Part 3 - one CPU, processes that only compute: the textbook scheduling policies, one time unit at
// a time.
#pragma once

#define MAX_JOBS 26

typedef enum { FCFS, RR, SPN, SRTN, HRRN, FEEDBACK } sched_policy_t;

typedef struct {
    int arrival, burst; // input
    int finish;         // output: turnaround = finish - arrival, waiting = turnaround - burst
} job_t;

// Runs the n jobs and fills in `finish`. RR and FEEDBACK use `quantum` (FEEDBACK doubles it at
// every level down). gantt[t] is the letter of the job on the CPU at time t ('A' is job 0, '.' is
// idle), up to `cap` characters with the final 0; it may be NULL. Returns the time at which the
// last job ends, or -1 if the input is not valid.
int schedule(job_t job[], int n, sched_policy_t policy, int quantum, char *gantt, int cap);

// Next CPU burst predicted by the exponential average: S(n+1) = a*T(n) + (1-a)*S(n).
double predict_burst(double alpha, double last_burst, double last_prediction);
