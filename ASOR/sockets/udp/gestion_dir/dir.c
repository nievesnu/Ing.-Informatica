#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

int main(int argc, char *argv[]) {

    struct addrinfo hints, *res, *p;
    int s;
    char host[NI_MAXHOST];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s host\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;     // IPv4 + IPv6
    hints.ai_socktype = 0;           // IMPORTANTE: no fijar tipo
    hints.ai_flags = NI_NUMERICHOST;              // NO AI_PASSIVE

    s = getaddrinfo(argv[1], NULL, &hints, &res);
    if (s != 0) {
        fprintf(stderr, "Error getaddrinfo(): %s\n", gai_strerror(s));
        exit(EXIT_FAILURE);
    }

    for (p = res; p != NULL; p = p->ai_next) {

        getnameinfo(
            p->ai_addr,
            p->ai_addrlen,
            host,
            sizeof(host),
            NULL,
            0,
            NI_NUMERICHOST
        );

        printf("%s\t%d\t%d\n",
               host,
               p->ai_family,
               p->ai_socktype);
    }

    freeaddrinfo(res);
    return 0;
}