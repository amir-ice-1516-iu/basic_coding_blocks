#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main(void)
{
    int sockets[2];
    char data[8];
    if (socketpair(AF_UNIX, SOCK_DGRAM, 0, sockets) != 0) {
        return 1;
    }
    int ok = send(sockets[0], "A", 1, 0) == 1 &&
             send(sockets[0], "BC", 2, 0) == 2 &&
             recv(sockets[1], data, sizeof data, MSG_DONTWAIT) == 1 && data[0] == 'A' &&
             recv(sockets[1], data, sizeof data, MSG_DONTWAIT) == 2 &&
             data[0] == 'B' && data[1] == 'C';
    close(sockets[0]);
    close(sockets[1]);
    if (ok) {
        puts("Datagram reads preserved both message boundaries.");
    }
    return !ok;
}
