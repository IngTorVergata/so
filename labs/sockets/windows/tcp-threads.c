// A server with one thread for every client: there is no fork to hand the socket to a child.
#include <winsock2.h>

#include "../../common-win.h"

enum { CLIENTS = 3 };

static struct sockaddr_in address;

// --8<-- [start:server]
static DWORD WINAPI serve(LPVOID arg) {
    SOCKET s = (SOCKET)arg; // passed by value: accept will soon return another one
    char buffer[64];
    int n;
    while ((n = recv(s, buffer, sizeof buffer, 0)) > 0) {
        send(s, buffer, n, 0); // an echo
    }
    closesocket(s);
    return 0;
}

static DWORD WINAPI server(LPVOID arg) {
    SOCKET listening = *(SOCKET *)arg;
    HANDLE t[CLIENTS];
    for (int i = 0; i < CLIENTS; i++) {
        SOCKET s = accept(listening, NULL, NULL);
        if (s == INVALID_SOCKET ||
            (t[i] = CreateThread(NULL, 0, serve, (LPVOID)s, 0, NULL)) == NULL) {
            die("accept");
        }
    }
    WaitForMultipleObjects(CLIENTS, t, TRUE, INFINITE);
    for (int i = 0; i < CLIENTS; i++) {
        CloseHandle(t[i]);
    }
    return 0;
}

// --8<-- [end:server]

int main(void) {
    WSADATA data;
    int length = sizeof address, good = 0;
    SOCKET s[CLIENTS];
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        die("WSAStartup");
    }
    SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (listening == INVALID_SOCKET ||
        bind(listening, (struct sockaddr *)&address, sizeof address) != 0 ||
        listen(listening, CLIENTS) != 0) {
        die("listen");
    }
    getsockname(listening, (struct sockaddr *)&address, &length);
    HANDLE t = CreateThread(NULL, 0, server, &listening, 0, NULL);
    for (int i = 0; i < CLIENTS; i++) { // all connected at the same time
        s[i] = socket(AF_INET, SOCK_STREAM, 0);
        if (s[i] == INVALID_SOCKET ||
            connect(s[i], (struct sockaddr *)&address, sizeof address) != 0) {
            die("connect");
        }
    }
    for (int i = CLIENTS - 1; i >= 0; i--) { // the last one speaks first: nobody waits for it
        char sent = (char)('a' + i), back = 0;
        send(s[i], &sent, 1, 0);
        recv(s[i], &back, 1, 0);
        good += sent == back;
        closesocket(s[i]);
    }
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
    closesocket(listening);
    WSACleanup();
    printf("%d clients served, the last one first\n", good);
    expect(good == CLIENTS, "echo");
}
