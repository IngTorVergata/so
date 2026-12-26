// The same calls as on UNIX, plus the start-up of the library and handles of type SOCKET.
#include <winsock2.h>

#include "../../common-win.h"

// --8<-- [start:winsock]
static DWORD WINAPI client(LPVOID to) {
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET || connect(s, to, sizeof(struct sockaddr_in)) == SOCKET_ERROR) {
        die("connect");
    }
    send(s, "hello", 5, 0); // write does not work on a SOCKET
    closesocket(s);         // nor does close
    return 0;
}

int main(void) {
    WSADATA data;
    char buffer[16] = {0};
    struct sockaddr_in me = {.sin_family = AF_INET};
    int length = sizeof me;

    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) { // mandatory, before any other call
        die("WSAStartup");
    }
    SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
    me.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (listening == INVALID_SOCKET || bind(listening, (struct sockaddr *)&me, sizeof me) != 0 ||
        listen(listening, 1) != 0) {
        die("listen");
    }
    getsockname(listening, (struct sockaddr *)&me, &length);
    HANDLE t = CreateThread(NULL, 0, client, &me, 0, NULL);
    SOCKET s = accept(listening, NULL, NULL);
    int n = recv(s, buffer, sizeof buffer - 1, 0);
    printf("received %d bytes: %s\n", n, buffer);
    expect(n == 5, "five bytes");
    WaitForSingleObject(t, INFINITE);
    closesocket(s);
    closesocket(listening);
    WSACleanup();
}

// --8<-- [end:winsock]
