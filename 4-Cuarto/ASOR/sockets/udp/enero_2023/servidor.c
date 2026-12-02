/*Escribe un programa servidor UDP que escuche en una dirección (IPv4 o IPv6
en cualquier formato) y puerto dados como argumentos. El servidor recibirá el nombre de un usuario
del sistema y devolverá su directorio de inicio (home directory) asociado. En caso de que el usuario
no exista, devolverá un mensaje de error informando.
*/
#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
//getpwnam
#include <errno.h>
#include <pwd.h>
#include <stdint.h>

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
        fprintf(stderr, "Usage: %s dir port\n", argv[0]);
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

    for (rp = result; rp != NULL; rp = rp->ai_next) {
        sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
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

    for (;;) {
        char buf[BUF_SIZE];
        char host[NI_MAXHOST], service[NI_MAXSERV];
        peer_addrlen = sizeof(peer_addr);
        nread = recvfrom(sfd, buf, BUF_SIZE, 0, (struct sockaddr *) &peer_addr, &peer_addrlen);
        
        if (nread == -1)
            continue;               /* Ignore failed request */
        
        buf[nread] = '\0';
        buf[strcspn(buf, "\n")] = '\0';   // quitar salto de línea

        //printf("Usuario recibido: %s\n", buf);

        struct passwd *pw = getpwnam(buf);
        char out[BUF_SIZE];

        if (pw == NULL) {
            snprintf(out, BUF_SIZE, "ERROR: usuario no encontrado\n");
        } else {
            snprintf(out, BUF_SIZE, "%s\n", pw->pw_dir);

            /*snprintf(out, BUF_SIZE,
                "Nombre: %s\n"
                "UID: %d\n"
                "GID: %d\n"
                "Home: %s\n"
                "Shell: %s\n",
                pw->pw_name,
                pw->pw_uid,
                pw->pw_gid,
                pw->pw_dir,
                pw->pw_shell);            
            */
        }

        sendto(sfd, out, strlen(out), 0,
               (struct sockaddr *)&peer_addr, peer_addrlen);

    }

    close(sfd);
    return 0;
}