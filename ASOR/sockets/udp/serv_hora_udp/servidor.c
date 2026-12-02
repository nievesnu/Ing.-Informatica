#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>

#define BUF_SIZE 500

int main(int argc, char *argv[]){
    int                      sfd, s;
    char                     buf[BUF_SIZE];
    ssize_t                  nread;
    socklen_t                peer_addrlen;
    struct addrinfo          hints;
    struct addrinfo          *result, *rp;
    struct sockaddr_storage  peer_addr;

    //esto es para el strftime
    char outstr[200];
    time_t t, d;
    struct tm *tmp;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
    hints.ai_socktype = SOCK_DGRAM; /* Datagram socket */
    hints.ai_flags = AI_PASSIVE;    /* For wildcard IP address */

    s = getaddrinfo(argv[1], argv[2], &hints, &result);
    if (s != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
        exit(EXIT_FAILURE);
    }
    /* getaddrinfo() returns a list of address structures.
    Try each address until we successfully bind(2).
    If socket(2) (or bind(2)) fails, we (close the socket
    and) try the next address. */

    for (rp = result; rp != NULL; rp = rp->ai_next) {
        sfd = socket(rp->ai_family, rp->ai_socktype,
                    rp->ai_protocol);
        if (sfd == -1)
            continue;

        if (bind(sfd, rp->ai_addr, rp->ai_addrlen) == 0)
            break;                  /* Success */

        close(sfd);
    }

    freeaddrinfo(result);           /* No longer needed */

    if (rp == NULL) {               /* No address succeeded */
        fprintf(stderr, "Could not bind\n");
        exit(EXIT_FAILURE);
    }

    /* Read datagrams and echo them back to sender. */

    for (;;) {
        char host[NI_MAXHOST], service[NI_MAXSERV];

        peer_addrlen = sizeof(peer_addr);
        nread = recvfrom(sfd, buf, BUF_SIZE, 0,
                        (struct sockaddr *) &peer_addr, &peer_addrlen);
        if (nread == -1)
            continue;               /* Ignore failed request */

        s = getnameinfo((struct sockaddr *) &peer_addr,
                        peer_addrlen, host, NI_MAXHOST,
                        service, NI_MAXSERV, NI_NUMERICSERV);
        printf("%zd bytes de %s:%s\n", nread, host, service);
        if (s == 0){
            time(&t);
            tmp = localtime(&t);
            //printf("Comando soportado %d\n", buf[0]);
            if(buf[0] == 't'){
                strftime(outstr, sizeof(outstr), "%X %p", tmp);
                //snprintf(outstr, sizeof(outstr), "");
            }else if(buf[0] == 'd'){
                strftime(outstr, sizeof(outstr), "%F", tmp);
                //snprintf(outstr, sizeof(outstr), "");

            }else if(buf[0] == 'q'){
                printf("Saliendo...\n");
                close(sfd);
                exit(EXIT_SUCCESS);
            }else{
                printf("Comando %c no soportado\n", buf[0]);
                outstr[0] = '\0';
            }
            sendto(sfd, outstr, strlen(outstr), 0,
                (struct sockaddr *)&peer_addr, peer_addrlen);
             
        }
        else
            fprintf(stderr, "getnameinfo: %s\n", gai_strerror(s));
    }
    close(sfd);
    exit(EXIT_SUCCESS);
}