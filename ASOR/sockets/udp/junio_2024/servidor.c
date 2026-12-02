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

    // Para el select
    int retval;
    fd_set rfds;

    // Para el tiempo
    char outstr[200];
    time_t t;
    struct tm *tmp;

    if (argc != 3) {
        fprintf(stderr, "Uso: %s dirección puerto\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;    /* IPv4 o IPv6 */
    hints.ai_socktype = SOCK_DGRAM; /* Socket UDP */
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
            break;                  /* Éxito */

        close(sfd);
    }

    freeaddrinfo(result);

    if (rp == NULL) {
        fprintf(stderr, "No se pudo hacer el bind\n");
        exit(EXIT_FAILURE);
    }

    for (;;) {
        FD_ZERO(&rfds);
        FD_SET(0, &rfds);    // Descriptor 0: Teclado (STDIN)
        FD_SET(sfd, &rfds);  // Descriptor sfd: Socket UDP

        // select bloqueará hasta que ocurra algo en el socket o en el teclado
        retval = select(sfd + 1, &rfds, NULL, NULL, NULL); 

        if (retval == -1) {
            perror("select()");
            break;
        }
        
        if (FD_ISSET(sfd, &rfds)) {//cliente envía un mensaje UDP
            peer_addrlen = sizeof(peer_addr);
            nread = recvfrom(sfd, buf, BUF_SIZE - 1, 0, (struct sockaddr *) &peer_addr, &peer_addrlen);
            if (nread == -1) continue;

            buf[nread] = '\0';

            char host[NI_MAXHOST], service[NI_MAXSERV];
            s = getnameinfo((struct sockaddr *) &peer_addr, peer_addrlen, host, NI_MAXHOST, service, NI_MAXSERV, NI_NUMERICHOST | NI_NUMERICSERV);
            
            if (s == 0) {
                printf("Mensaje de UDP [%s:%s]\n", host, service); // dirección y puerto del cliente en el terminal
            }

            // Procesar la hora
            t = time(NULL);
            tmp = localtime(&t);

            if (tmp == NULL) {
                perror("localtime");
                continue;
            }
            
            if (strftime(outstr, sizeof(outstr), "%T\n", tmp) !=0){
                sendto(sfd, outstr, strlen(outstr), 0, (struct sockaddr *) &peer_addr, peer_addrlen);
            }
        }
        
        if (FD_ISSET(0, &rfds)) {//terminal del servidor
            nread = read(0, buf, BUF_SIZE - 1);
            
            if (nread > 0) {
                 // Procesar la hora
                t = time(NULL);
                tmp = localtime(&t);

                if (tmp == NULL) {
                    perror("localtime");
                    continue;
                }
                buf[nread] = '\0';
                //printf("%s", buf); //hacemos un eco de lo que el servidor escribe
                if (strftime(outstr, sizeof(outstr), "%T\n", tmp) !=0){
                    printf("%s", outstr);                
                }

            }
            
        }
    }

    close(sfd);
    return 0;
}

/*for infinito
      |
      v
preparo select()
      |
      v
select() espera
      |
      +------ teclado --> fgets() --> printf()
      |
      +------ UDP -----> recvfrom()
                            |
                            v
                      peer_addr = cliente
                      nread = bytes
                      buf[nread]='\0'
                            |
                            v
                      getnameinfo()
                            |
                            v
                     imprimir IP:puerto
                            |
                            v
                        calcular hora
                            |
                            v
                         sendto()
                            |
                            v
                       vuelve al for*/