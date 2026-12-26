// UDP: no connection, every sendto is a separate datagram. The byte order of the numbers.
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    // --8<-- [start:udp]
    struct sockaddr_in me = {.sin_family = AF_INET}, from;
    socklen_t length = sizeof me;
    uint32_t number;
    int server = socket(AF_INET, SOCK_DGRAM, 0), client = socket(AF_INET, SOCK_DGRAM, 0);

    me.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (server == -1 || client == -1 || bind(server, (struct sockaddr *)&me, sizeof me) == -1) {
        die("bind");
    }
    getsockname(server, (struct sockaddr *)&me, &length);

    number = htonl(258); // 0x00000102 travels as 00 00 01 02 on every machine
    if (sendto(client, &number, sizeof number, 0, (struct sockaddr *)&me, sizeof me) == -1) {
        die("sendto");
    }
    length = sizeof from;
    if (recvfrom(server, &number, sizeof number, 0, (struct sockaddr *)&from, &length) == -1) {
        die("recvfrom"); // `from` is where an answer should go
    }
    printf("received %u from port %d\n", ntohl(number), ntohs(from.sin_port));
    // --8<-- [end:udp]
    expect(ntohl(number) == 258, "byte order");
    close(client);
    close(server);
}
