// Part 4 - rotating disks and indexed files.
#pragma once

typedef enum { DISK_FCFS, DISK_SSTF, DISK_SCAN, DISK_CSCAN } disk_policy_t;

#define MAX_REQUESTS 64

// Tracks crossed by the head, starting from `head`, to serve the n requests; order[] receives the
// tracks in the order they are served. SCAN and C-SCAN start upwards and turn at the last request,
// not at the edge of the disk. Returns -1 if n is out of range.
int disk_schedule(const int track[], int n, int head, disk_policy_t policy, int order[]);

// Milliseconds to read `bytes` consecutive bytes: seek (s + m*n), half a turn on average, transfer
// b/(r*N).
double disk_access_ms(double startup, double per_track, int tracks, double rpm, double bytes,
                      double track_bytes);

// How many levels of index lead to block `block` of a file: 0 is direct, 1 single indirect, ... -1
// out of range.
int inode_level(long long block, int direct, int per_block);

// Largest file, in blocks, with `direct` direct entries plus a single, a double and a triple
// indirect one.
long long inode_max_blocks(int direct, int per_block);
