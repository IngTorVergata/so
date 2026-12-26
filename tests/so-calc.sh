#!/bin/sh
# The calculator from the outside: a few answers that are in the pages, and wrong input that must be refused.
set -u
calc=$1
has() { # has TEXT ARGUMENTS...: the output contains TEXT
    text=$1
    shift
    "$calc" "$@" | grep -qF -- "$text" || { echo "so-calc $*: \"$text\" not found"; exit 1; }
}
refuses() {
    if "$calc" "$@" >/dev/null 2>&1; then
        echo "so-calc $*: should have failed"
        exit 1
    fi
}
has "mean turnaround 8.60" sched fcfs 0:3 2:6 4:4 6:5 8:2
has "CPU: ABAABA" sched feedback 1 0:4 0:2
has "9 faults out of 12" pages fifo 3 1 2 3 4 1 2 5 1 2 3 4 5
has "426: must wait" fit first 100,500,200,300,600 212 417 112 426
has "page 2, offset 8" address 8200 4096
has "248 tracks crossed" disk sstf 100 55 58 39 18 90 160 150 38 184
has "2113674 blocks" inode 512 4 10
has "back-off" mutex
refuses nonsense
refuses sched fcfs
refuses sched rr 0 0:3
refuses sched fcfs 3
refuses pages lru 0 1 2
refuses disk scan 10 x
echo "so-calc: ok"
