#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200112L

#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define BUF_SIZE 500

int main(int argc, char *argv[]) {
    int sfd, s;
    size_t len;
    ssize_t nread;
    char buf[BUF_SIZE];
    struct addrinfo hints;
    struct addrinfo *result, *rp;

    if (argc < 3) {
        fprintf(stderr, "Usage: %s host port msg...\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    /* Obtener la(s) dirección(es) que coincidan con host/port */
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;    /* Permitir IPv4 o IPv6 */
    hints.ai_socktype = SOCK_DGRAM; /* Socket de datagramas (UDP) */
    hints.ai_flags = 0;
    hints.ai_protocol = 0;          /* Cualquier protocolo */

    s = getaddrinfo(argv[1], argv[2], &hints, &result);
    if (s != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
        exit(EXIT_FAILURE);
    }

    /* getaddrinfo() devuelve una lista de estructuras de direcciones.
       Probamos con cada dirección hasta que logremos conectar (connect(2)) con éxito.
       Si socket(2) (o connect(2)) falla, cerramos el socket e intentamos con la siguiente. */
    for (rp = result; rp != NULL; rp = rp->ai_next) {
        sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sfd == -1)
            continue;

        if (connect(sfd, rp->ai_addr, rp->ai_addrlen) != -1)
            break;                  /* Éxito */

        close(sfd);
    }

    freeaddrinfo(result);           /* Ya no es necesario */

    if (rp == NULL) {               /* Ninguna dirección tuvo éxito */
        fprintf(stderr, "Could not connect\n");
        exit(EXIT_FAILURE);
    }

    /* Enviar los argumentos restantes de la línea de comandos como datagramas
       independientes, y leer las respuestas del servidor (tal cual viene en el manual) */
    for (int j = 3; j < argc; j++) {
        len = strlen(argv[j]) + 1;
                /* +1 para incluir el byte nulo de terminación */

        if (len > BUF_SIZE) {
            fprintf(stderr, "Ignoring long message in argument %d\n", j);
            continue;
        }

        if (write(sfd, argv[j], len) != len) {
            fprintf(stderr, "partial/failed write\n");
            exit(EXIT_FAILURE);
        }

        nread = read(sfd, buf, BUF_SIZE);
        if (nread == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        /* Como nuestro servidor imprime y hace close() inmediatamente, 
           el read de este cliente recibirá 0 bytes (Fin de Fichero / Puerto cerrado) 
           en lugar de quedarse bloqueado esperando datos. */
        if (nread > 0) {
            printf("Received %zd bytes: %s\n", nread, buf);
        }
    }

    close(sfd);
    return EXIT_SUCCESS;
}