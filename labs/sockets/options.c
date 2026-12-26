// A server that does not wait for ever and does not die when the client goes away.
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    int pair[2]; // two connected sockets: [0] is the server, [1] the client
    char buffer[8];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, pair) == -1) {
        die("socketpair");
    }
    // --8<-- [start:timeout]
    struct timeval limit = {.tv_usec = 100000}; // a tenth of a second
    setsockopt(pair[0], SOL_SOCKET, SO_RCVTIMEO, &limit, sizeof limit);
    ssize_t n = recv(pair[0], buffer, sizeof buffer, 0); // the client says nothing
    printf("recv: %zd, %s\n", n, errno == EAGAIN ? "timeout" : strerror(errno));
    // --8<-- [end:timeout]
    expect(n == -1 && errno == EAGAIN, "timeout");

    // --8<-- [start:waitall]
    write(pair[1], "ab", 2);
    write(pair[1], "cd", 2);
    n = recv(pair[0], buffer, 4, MSG_WAITALL); // not less than 4 bytes, unless the stream ends
    printf("recv with MSG_WAITALL: %zd bytes\n", n);
    // --8<-- [end:waitall]
    expect(n == 4, "all the bytes");

    // --8<-- [start:sigpipe]
    signal(SIGPIPE, SIG_IGN); // the default action would end the server
    close(pair[1]);           // the client goes away
    n = send(pair[0], "late", 4, 0);
    printf("send: %zd, %s\n", n, strerror(errno));
    // --8<-- [end:sigpipe]
    expect(n == -1 && errno == EPIPE, "broken pipe");
    close(pair[0]);
}
