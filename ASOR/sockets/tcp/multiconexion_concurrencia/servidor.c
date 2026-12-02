#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

#define BUF_SIZE 500

void manejador(int sig)
{
    pid_t pid;
    int saved_errno = errno;

    while ((pid = waitpid(-1, NULL, WNOHANG)) > 0) {
        printf("Hijo %d finalizado\n", pid);
    }
}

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
    
    // BUENA PRÁCTICA DE EXAMEN: Evitar zombis ignorando la señal de muerte de los hijos
    signal(SIGCHLD, SIG_IGN);

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
    hints.ai_socktype = SOCK_STREAM; /* Stream socket */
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
        perror("bind");
        close(sfd);
    }

    freeaddrinfo(result);           /* No longer needed */

    if (rp == NULL) {               /* No address succeeded */
        fprintf(stderr, "Could not bind\n");
        exit(EXIT_FAILURE);
    }

    if(listen(sfd,5)== -1){
        perror("listen");
        exit(EXIT_FAILURE);
    }
    /* Read sock streams and echo them back to sender. */

    signal(SIGCHLD, manejador);

    for (;;) {
        char host[NI_MAXHOST], service[NI_MAXSERV];

        peer_addrlen = sizeof(peer_addr);
        //esperar y aceptar conexion
        cfd = accept(sfd, (struct sockaddr *) &peer_addr, &peer_addrlen);
        if (cfd == -1) {
            perror("accept");
            continue; /* Si falla este cliente, esperamos al siguiente */
        }
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            close(cfd);
            continue;
        }

        // HIJO
        if (pid == 0) {
            close(sfd); //el hijo no acepta clientes
            s = getnameinfo((struct sockaddr *) &peer_addr,
                            peer_addrlen, host, NI_MAXHOST,
                            service, NI_MAXSERV, NI_NUMERICSERV);
            if (s == 0)
                printf("Conexión desde %s %s (Atendida por hijo PID: %d)\n", host, service, getpid());
            else
                fprintf(stderr, "getnameinfo: %s\n", gai_strerror(s));

            // 3. LEER EL TEXTO ENVIADO POR EL CLIENTE (TCP usa recv o read)
            while ((nread = recv(cfd, buf, BUF_SIZE, 0)) > 0) {
                buf[nread] = '\0'; // Aseguramos el string en C por seguridad
                // 4. DEVOLVER EL TEXTO AL CLIENTE (TCP usa send o write)
                if (send(cfd, buf, nread, 0) != nread) {
                    perror("send");
                    break;
                }
            }
            if (nread == 0) {
                printf("Conexion terminada en hijo PID %d.\n", getpid());
            }
            if (nread == -1) {
                perror("recv");
            }

            // 5. CERRAR LA CONEXIÓN CON ESTE CLIENTE
            close(cfd);
            printf("Conexión cerrada con %s:%s en hijo PID %d\n\n", host, service, getpid());
            exit(EXIT_SUCCESS); //el hijo muere
        }else{ // Cerramos el cfd en el padre
            close(cfd); 
            // El bucle for(;;) da la vuelta y hace accept() a por otro cliente.
        }
    }
    close(sfd);
    return 0;
}