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

    int main(int argc, char *argv[]){
    //esta cabecera la duplicamos para tener socket de udp y tcp
    int                      s, sfd_udp, s2, sfd_tcp, cfd = -1;
    char                     buf[BUF_SIZE];
    ssize_t                  nread;
    socklen_t                peer_addrlen;
    //duplicamos hints result y rp con _udp y _tcp
    struct addrinfo          hints_udp, hints_tcp;
    struct addrinfo          *result_udp, *rp_udp,  *result_tcp, *rp_tcp;
    struct sockaddr_storage  peer_addr;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s dir port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    //udp
    memset(&hints_udp, 0, sizeof(hints_udp));
    hints_udp.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
    hints_udp.ai_socktype = SOCK_DGRAM; /* Datagram socket */
    hints_udp.ai_flags = AI_PASSIVE;   

    s = getaddrinfo(argv[1], argv[2], &hints_udp, &result_udp);
    if (s != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
        exit(EXIT_FAILURE);
    }

    for (rp_udp = result_udp; rp_udp != NULL; rp_udp = rp_udp->ai_next) {
        sfd_udp = socket(rp_udp->ai_family, rp_udp->ai_socktype,
                    rp_udp->ai_protocol);
        if (sfd_udp == -1)
            continue;
        if (bind(sfd_udp, rp_udp->ai_addr, rp_udp->ai_addrlen) == 0)
            break;             
        close(sfd_udp);
    }

    freeaddrinfo(result_udp);          
    if (rp_udp == NULL) {             
        fprintf(stderr, "Could not bind\n");
        exit(EXIT_FAILURE);
    }

    //comienza tcp
    memset(&hints_tcp, 0, sizeof(hints_tcp));
    hints_tcp.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
    hints_tcp.ai_socktype = SOCK_STREAM; /* Stream socket */
    hints_tcp.ai_flags = AI_PASSIVE;    /* For wildcard IP address */

    s2 = getaddrinfo(argv[1], argv[2], &hints_tcp, &result_tcp);
    if (s != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
        exit(EXIT_FAILURE);
    }

    for (rp_tcp = res_tcp; rp_tcp != NULL; rp_tcp = rp_tcp->ai_next) {
        sfd_tcp = socket(rp_tcp->ai_family, rp_tcp->ai_socktype, rp_tcp->ai_protocol);
        if (sfd_tcp == -1)
            continue;
        if (bind(sfd_tcp, rp_tcp->ai_addr, rp_tcp->ai_addrlen) == 0)
            break;
        close(sfd_tcp);
    }

    freeaddrinfo(res_tcp);

    if (rp_tcp == NULL) {
        fprintf(stderr, "No se pudo hacer bind TCP\n");
        exit(EXIT_FAILURE);
    }

    if (listen(sfd_tcp, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    fd_set rfds;
    int maxfd;

    FD_ZERO(&rfds);
    FD_SET(sfd_tcp, &rfds);
    FD_SET(sfd_udp, &rfds);
    FD_SET(0, &rfds);   // terminal

    if (cfd != -1)
        FD_SET(cfd, &rfds);

    maxfd = sfd_udp;
    if (sfd_tcp > maxfd) maxfd = sfd_tcp +1;
    if (cfd > maxfd) maxfd = cfd + 1;
    maxfd++;

    int ready = select(maxfd, &rfds, NULL, NULL, NULL);

    if (ready == -1) {
        perror("select");
        continue;
    }
    if (FD_ISSET(0, &rfds)) { //terminal
        fgets(buf, BUF_SIZE, stdin);
        buf[strcspn(buf, "\n")] = '\0';
        printf("Terminal: %s\n", buf);
    }

    if (FD_ISSET(sfd_udp, &rfds)) { //udp
        socklen_t len = sizeof(peer_addr);
        ssize_t n = recvfrom(sfd_udp, buf, BUF_SIZE - 1, 0, (struct sockaddr *)&peer_addr, &len);
        buf[n] = '\0';

        printf("UDP: %s\n", buf);

        sendto(sfd_udp, buf, strlen(buf), 0, (struct sockaddr *)&peer_addr, len);
    }

    if (FD_ISSET(sfd_tcp, &rfds)) {//tcp conexion
        cfd = accept(sfd_tcp, (struct sockaddr *)&peer_addr, &peer_addrlen);
        printf("Nueva conexión TCP\n");
        continue;
    }

    if (cfd != -1 && FD_ISSET(cfd, &rfds)) {//Mensaje TCP del cliente
        ssize_t n = recv(cfd, buf, BUF_SIZE - 1, 0);
        if (n <= 0) {
            close(cfd);
            cfd = -1;
        } else {
            buf[n] = '\0';
            printf("TCP: %s\n", buf);
            send(cfd, buf, strlen(buf), 0);
        }
    }
}
