#!/bin/sh
# Downloads the example programs of the course into materiale/ (ignored by git: they are the teacher's) and puts
# the C files in order with the style of this repository.
set -eu
page=https://francescoquaglia.github.io/TEACHING/SISTEMI-OPERATIVI/CURRENT/SOFTWARE-EXAMPLES
cd "$(dirname "$0")/.."
mkdir -p materiale
for name in C-BASICS PROCESSES-AND-THREADS CPU-SCHEDULING VIRTUAL-FILE-SYSTEM PIPES-MESSAGES MEMORY-MANAGEMENT \
    SYNCHRONIZATION EVENTS-AND-SIGNALS SOCKETS; do
    echo "$name"
    curl -sSfL "$page/$name.tar" | tar xf - -C materiale
done
find materiale -name '._*' -delete
# --sort-includes=0: on Windows and with macros defined before an #include the order matters.
find materiale -name '*.[ch]' -exec clang-format -i --style=file --sort-includes=0 {} +
