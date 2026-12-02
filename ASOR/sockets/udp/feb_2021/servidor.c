#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h> //p[ara fichero path]
#include <sys/stat.h>
#include <sys/types.h>

#define BUF_SIZE 500

int main(int argc, char *argv[]){
    int                      sfd, s;
    char                     buf[BUF_SIZE];
    ssize_t                  nread;
    socklen_t                peer_addrlen;
    struct addrinfo          hints;
    struct addrinfo          *result, *rp;
    struct sockaddr_storage  peer_addr;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s dir, port\n", argv[0]);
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
        nread = recvfrom(sfd, buf, BUF_SIZE, 0, (struct sockaddr *) &peer_addr, &peer_addrlen);
        if (nread == -1)
            continue;               /* Ignore failed request */

        s = getnameinfo((struct sockaddr *) &peer_addr, peer_addrlen, host, NI_MAXHOST, service, NI_MAXSERV, NI_NUMERICSERV);

        char out[200];
        char tipo[50];
        struct stat sb;

        if (s == 0){
            printf("Received bytes from %s:%s for %s\n", host, service, buf);
            if(lstat(buf, &sb) == 0){
                switch (sb.st_mode & S_IFMT) {
                    case S_IFBLK:  strcpy(out, "File type:                block device\n");            break;
                    case S_IFCHR:  strcpy(out, "File type:                character device\n");        break;
                    case S_IFDIR:  strcpy(out, "File type:                directory\n");               break;
                    case S_IFIFO:  strcpy(out, "File type:                FIFO/pipe\n");               break;
                    case S_IFLNK:  strcpy(out, "File type:                symlink\n");                 break;
                    case S_IFREG:  strcpy(out, "File type:                regular file\n");            break;
                    case S_IFSOCK: strcpy(out, "File type:                socket\n");                  break;
                    default:       strcpy(out, "File type:                unknown?\n");                break;
                }

            }else{
                strcpy(out, "NO existe");
            }
        
        }else
            fprintf(stderr, "getnameinfo: %s\n", gai_strerror(s));

        if (sendto(sfd, out, strlen(out), 0, (struct sockaddr *) &peer_addr,
                    peer_addrlen) != strlen(out))
        {
            fprintf(stderr, "Error sending response\n");
        }
    }
}