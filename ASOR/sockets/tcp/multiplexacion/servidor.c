#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/select.h>

#define BUF_SIZE 500
#define MAX_CLIENTS 100 // Número máximo de clientes simultáneos

int main(int argc, char *argv[]){
    int                      sfd, s, cfd;
    char                     buf[BUF_SIZE];
    ssize_t                  nread;
    socklen_t                peer_addrlen;
    struct addrinfo          hints;
    struct addrinfo          *result, *rp;
    struct sockaddr_storage  peer_addr;

    // Array para almacenar los sockets de los clientes conectados
    int client_sockets[MAX_CLIENTS];
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = -1; // -1 significa posición vacía
    }

    if (argc != 3) {
        fprintf(stderr, "Usage: %s host port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;     /* Allow IPv4 or IPv6 */
    hints.ai_socktype = SOCK_STREAM; /* Stream socket (TCP) */
    hints.ai_flags = AI_PASSIVE;    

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

    freeaddrinfo(result);           

    if (rp == NULL) {               
        fprintf(stderr, "Could not bind\n");
        exit(EXIT_FAILURE);
    }

    if(listen(sfd, 5) == -1){
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Servidor TCP Multiplexado listo...\n");

    for (;;) {
        fd_set rfds;
        int max_fd = sfd;

        // 1. Inicializar el conjunto de descriptores
        FD_ZERO(&rfds);
        FD_SET(sfd, &rfds); // Vigilamos siempre el socket de escucha general

        // Añadimos al conjunto los sockets de todos los clientes activos
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] != -1) {
                FD_SET(client_sockets[i], &rfds);
                if (client_sockets[i] > max_fd) {
                    max_fd = client_sockets[i]; // Buscamos el descriptor más alto
                }
            }
        }

        // 2. Esperar a que ocurra algo en cualquier socket (Bloqueo controlado)
        s = select(max_fd + 1, &rfds, NULL, NULL, NULL);
        if (s == -1) {
            perror("select");
            continue;
        }

        // =================================================================
        // CASO A: NUEVA CONEXIÓN ENTRANTE (Alguien llama al sfd principal)
        // =================================================================
        if (FD_ISSET(sfd, &rfds)) {
            char host[NI_MAXHOST], service[NI_MAXSERV];
            peer_addrlen = sizeof(peer_addr);
            
            cfd = accept(sfd, (struct sockaddr *) &peer_addr, &peer_addrlen);
            if (cfd == -1) {
                perror("accept");
            } else {
                s = getnameinfo((struct sockaddr *) &peer_addr, peer_addrlen,
                                host, NI_MAXHOST, service, NI_MAXSERV, NI_NUMERICSERV);
                if (s == 0)
                    printf("Nueva conexión desde %s:%s\n", host, service);

                // Guardamos el nuevo cliente en nuestro array
                int guardado = 0;
                for (int i = 0; i < MAX_CLIENTS; i++) {
                    if (client_sockets[i] == -1) {
                        client_sockets[i] = cfd;
                        guardado = 1;
                        break;
                    }
                }
                if (!guardado) {
                    fprintf(stderr, "Servidor lleno, rechazando cliente\n");
                    close(cfd);
                }
            }
        }

        // =================================================================
        // CASO B: UN CLIENTE EXISTENTE NOS HA ENVIADO DATOS (O HA CERRADO)
        // =================================================================
        for (int i = 0; i < MAX_CLIENTS; i++) {
            int current_cfd = client_sockets[i];
            
            if (current_cfd != -1 && FD_ISSET(current_cfd, &rfds)) {
                nread = recv(current_cfd, buf, BUF_SIZE, 0);
                
                if (nread > 0) {
                    buf[nread] = '\0';
                    // Hacemos el Eco
                    if (send(current_cfd, buf, nread, 0) != nread) {
                        perror("send");
                    }
                } 
                // Si nread es 0 significa que el cliente cerró la conexión (FIN)
                else {
                    if (nread == 0) {
                        printf("Cliente desconectado (Socket %d).\n", current_cfd);
                    } else {
                        perror("recv error");
                    }
                    
                    // Limpieza: cerramos el socket y liberamos el hueco en el array
                    close(current_cfd);
                    client_sockets[i] = -1;
                }
            }
        }
    }

    close(sfd);
    return 0;
}