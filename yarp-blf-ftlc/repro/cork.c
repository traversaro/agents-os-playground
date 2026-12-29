// Send 5 bytes over the loopback with TCP_CORK, remove TCP_CORK, and print how long the other side waits for them.
// Linux sends the data at once when TCP_CORK is removed
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
int main() {
#ifndef TCP_CORK
    puts("no TCP_CORK");
#else
    struct sockaddr_in a = {0};
    socklen_t n = sizeof a;
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    int l = socket(AF_INET, SOCK_STREAM, 0), c = socket(AF_INET, SOCK_STREAM, 0), on = 1, off = 0;
    if (bind(l, (struct sockaddr *)&a, sizeof a) || listen(l, 1) || getsockname(l, (struct sockaddr *)&a, &n) ||
        connect(c, (struct sockaddr *)&a, sizeof a)) return perror("socket"), 1;
    int s = accept(l, 0, 0);
    char b[8];
    struct timeval x, y;
    int r1 = setsockopt(c, IPPROTO_TCP, TCP_CORK, &on, sizeof on);
    write(c, "hello", 5);
    int r2 = setsockopt(c, IPPROTO_TCP, TCP_CORK, &off, sizeof off);
    gettimeofday(&x, 0);
    long k = read(s, b, sizeof b);
    gettimeofday(&y, 0);
    double t = (y.tv_sec - x.tv_sec) + (y.tv_usec - x.tv_usec) / 1e6;
    printf("setsockopt: %d %d, read %ld bytes after %.3f s\n", r1, r2, k, t);
    return t > 1;
#endif
}
