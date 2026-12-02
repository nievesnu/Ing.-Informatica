#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define BUF_SIZE 500

int main(int argc, char *argv[])
{
    int              sfd, s;
    char             buf[BUF_SIZE];
    size_t           len;
    ssize_t          nread;
    struct addrinfo  hints;
    struct addrinfo  *result, *rp;

    if (argc < 3) {
        fprintf(stderr, "Usage: %s host port msg...\n", argv[0]);
        exit(EXIT_FAILURE);
    }/* Obtain address(es) matching host/port. */

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
    hints.ai_socktype = SOCK_STREAM; /* Datagram socket */

    s = getaddrinfo(argv[1], argv[2], &hints, &result);
    if (s != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
        exit(EXIT_FAILURE);
    }

    /* getaddrinfo() returns a list of address structures.
        Try each address until we successfully connect(2).
        If socket(2) (or connect(2)) fails, we (close the socket
        and) try the next address. */

    for (rp = result; rp != NULL; rp = rp->ai_next) {
        sfd = socket(rp->ai_family, rp->ai_socktype,
                    rp->ai_protocol);
        if (sfd == -1)
            continue;if (connect(sfd, rp->ai_addr, rp->ai_addrlen) != -1)
            break;                  /* Success */

        close(sfd);
    }

    freeaddrinfo(result);           /* No longer needed */

    if (rp == NULL) {               /* No address succeeded */
        fprintf(stderr, "Could not connect\n");
        exit(EXIT_FAILURE);
    }

    /* Send remaining command-line arguments as separate
        datagrams, and read responses from server. */

    // fgets lee del teclado (stdin) hasta que el usuario pulsa Enter o Ctrl+D
    while (fgets(buf, BUF_SIZE, stdin) != NULL) {
        // 1. COMPROBAR CONDICIÓN DE SALIDA
        // Si el usuario escribe solo 'Q' y pulsa enter, salimos del bucle
        if (strcmp(buf, "Q\n") == 0) {
            break; 
        }

        // 2. ENVIAR AL SERVIDOR
        // Enviamos la cadena (incluyendo el '\n' que captura fgets)
        size_t len = strlen(buf);
        if (send(sfd, buf, len, 0) != (ssize_t)len) {
            perror("send");
            break;
        }

        // 3. RECIBIR RESPUESTA DEL SERVIDOR
        // No usamos un 'while' aquí para evitar quedarnos bloqueados. 
        // Esperamos una única ráfaga/respuesta del Eco.
        nread = recv(sfd, buf, BUF_SIZE - 1, 0); 
        if (nread > 0) {
            buf[nread] = '\0'; // Asegurar el fin de cadena para printf
            printf("%s", buf); // Imprime la respuesta tal cual (ya trae el \n)
            fflush(stdout);    // Asegura que se vuelque a la pantalla inmediatamente
        } else if (nread == 0) {
            printf("El servidor cerró la conexión inesperadamente.\n");
            break;
        } else {
            perror("recv");
            break;
        }
    }

    exit(EXIT_SUCCESS);
}