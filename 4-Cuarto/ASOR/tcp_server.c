/* tcp_server.c - Servidor TCP que envía la dirección IP del cliente */ 
#include<stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Uso: %s <direccion> <puerto>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    const char *addr = argv[1];
    int port = atoi(argv[2]);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in servaddr, cliaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(addr);
    servaddr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("bind");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    socklen_t clilen = sizeof(cliaddr);

    while (1)
    {
        int connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd < 0)
        {
            perror("accept");
            continue;
        }
        char clientIP[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &cliaddr.sin_addr, clientIP, sizeof(clientIP));
        printf("Conexión desde %s\n", clientIP);

        // Echo: Enviar la dirección IP al cliente en cada mensaje recibido
        char buffer[100];
        int n;
        while ((n = read(connfd, buffer, sizeof(buffer) - 1)) > 0)
        {
            buffer[n] = '\0';
            write(connfd, clientIP, strlen(clientIP));
        }
        close(connfd);
    }
    close(sockfd);
    return 0;
}
