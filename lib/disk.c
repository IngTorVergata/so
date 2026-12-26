#include "disk.h"

#include <stdlib.h>

// --8<-- [start:disk]
int disk_schedule(const int track[], int n, int head, disk_policy_t policy, int order[]) {
    int served[MAX_REQUESTS] = {0}, crossed = 0, up = 1;
    if (n < 1 || n > MAX_REQUESTS) {
        return -1;
    }
    for (int k = 0; k < n; k++) {
        int next = -1;
        while (next < 0) {
            for (int i = 0; i < n; i++) {
                if (served[i]) {
                    continue;
                }
                int d = abs(track[i] - head);
                if (policy == DISK_FCFS) { // the oldest request
                    next = i;
                    break;
                }
                if (policy != DISK_SSTF && (up ? track[i] < head : track[i] > head)) {
                    continue; // behind the head
                }
                if (next < 0 || d < abs(track[next] - head)) {
                    next = i;
                }
            }
            if (next >= 0) {
                break;
            }
            if (policy == DISK_SCAN) {
                up = !up; // nothing ahead: the lift turns
            } else {      // C-SCAN: straight back to the lowest request
                int low = -1;
                for (int i = 0; i < n; i++) {
                    if (!served[i] && (low < 0 || track[i] < low)) {
                        low = track[i];
                    }
                }
                crossed += head - low;
                head = low;
            }
        }
        crossed += abs(track[next] - head);
        head = order[k] = track[next];
        served[next] = 1;
    }
    return crossed;
}

// --8<-- [end:disk]

double disk_access_ms(double startup, double per_track, int tracks, double rpm, double bytes,
                      double track_bytes) {
    double turn = 60000 / rpm;
    return (tracks ? startup + per_track * tracks : 0) + turn / 2 + turn * bytes / track_bytes;
}

// --8<-- [start:inode]
int inode_level(long long block, int direct, int per_block) {
    long long reach = direct, covered = 1;
    if (block < 0) {
        return -1;
    }
    for (int level = 0; level <= 3; level++) {
        if (block < reach) {
            return level;
        }
        covered *= per_block; // blocks reached by one more level of index
        reach += covered;
    }
    return -1;
}

// --8<-- [end:inode]

long long inode_max_blocks(int direct, int per_block) {
    long long k = per_block;
    return direct + k + k * k + k * k * k;
}
