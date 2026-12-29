// Resolve the name of this machine and a name that needs no DNS, and print the times
#include <netdb.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
int main() {
    char h[256];
    gethostname(h, sizeof h);
    const char *names[] = {h, "localhost"};
    for (int i = 0; i < 2; i++) {
        struct timeval a, b;
        struct addrinfo *r = 0, hints = {0};
        hints.ai_family = AF_INET;
        gettimeofday(&a, 0);
        int e = getaddrinfo(names[i], 0, &hints, &r);
        gettimeofday(&b, 0);
        printf("getaddrinfo(\"%s\"): %s, %.2f s\n", names[i], e ? gai_strerror(e) : "found", (b.tv_sec - a.tv_sec) + (b.tv_usec - a.tv_usec) / 1e6);
    }
}
