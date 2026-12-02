#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>
#include <sys/resource.h>

#define BUF_SIZE 500

int main(int argc, char *argv[]){
    int                      sfd, s, cfd;
    char                     buf[BUF_SIZE];
    ssize_t                  nread;
    socklen_t                peer_addrlen;
    struct addrinfo          hints;
    struct addrinfo          *result, *rp;
    struct sockaddr_storage  peer_addr;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s host port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
    hints.ai_socktype = SOCK_STREAM; /* Datagram socket */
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

    if(listen(sfd, 5) == -1){
        perror("listen");
        exit(EXIT_FAILURE);
    }
    /* Read datagrams and echo them back to sender. */

    for (;;) {
        char host[NI_MAXHOST], service[NI_MAXSERV];
        char buf[200];
        pid_t pid;

        peer_addrlen = sizeof(peer_addr);
        cfd = accept(sfd, (struct sockaddr *) &peer_addr, &peer_addrlen);

        if (cfd == -1) {
            perror("accept");
            continue;
        }

        s = getnameinfo((struct sockaddr *) &peer_addr, peer_addrlen, host, NI_MAXHOST, service, NI_MAXSERV, NI_NUMERICSERV);
        if (s == 0)
            printf("Conexión desde %s %s\n", host, service);
        else
            fprintf(stderr, "getnameinfo: %s\n", gai_strerror(s));
        
        while (nread = recv(cfd, buf, BUF_SIZE - 1, 0)  > 0){
            buf[nread] = '\0';
            buf[strcspn(buf, "\n")] = '\0';
            if (strlen(buf) == 0) continue;
            
            printf("PID recibido: %s\n", buf);

            pid = atoi(buf);

            errno = 0;
            int nice_value = getpriority(PRIO_PROCESS, pid);

            if (nice_value == -1 && errno != 0){/* El proceso no existe */
                snprintf(buf, BUF_SIZE, "Proceso %s no encontrado\n", buf);
                printf("PID[%s]: No encontrado\n", buf);
            } else {
                printf("PID[%d]: %d\n", pid, nice_value);
                snprintf(buf, BUF_SIZE, "%d\n", nice_value);
            }
            send(cfd, buf, strlen(buf), 0);
        }
        if (nread == 0) {
            printf("Conexion terminada.\n");
        }
        if (nread == -1) {
            perror("recv");
        }
        close(cfd);
        printf("Conexión cerrada con %s:%s\n\n", host, service);
    }
    close(sfd);
    return 0;
}