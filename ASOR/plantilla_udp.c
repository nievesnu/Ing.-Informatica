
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

int main(int argc, char *argv[]) {
    int sfd, s;
    struct addrinfo hints;
    struct addrinfo *result, *rp;

    if (argc != 3) {
        fprintf(stderr, "Uso: %s <host_o_IP> <puerto>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;     /* Permite IPv4 o IPv6 */
    hints.ai_socktype = SOCK_DGRAM;  /* UDP */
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
        fprintf(stderr, "Could not bind\n");
        exit(EXIT_FAILURE);
    }

    for (;;) {  // Bucle para procesar datagramas UDP independientes
    struct sockaddr_storage peer_addr; // Búfer para guardar la IP/puerto del cliente que nos escriba.
    socklen_t peer_addrlen = sizeof(peer_addr); // Inicializamos el tamaño (obligatorio restablecer aquí).
    char buf[BUF_SIZE]; // Búfer para guardar los caracteres que nos envía el cliente.

    memset(buf, 0, sizeof(buf)); // Limpiamos el búfer para que no tenga "basura" de ejecuciones anteriores.
    
    // 1. RECVFROM: Nos bloqueamos aquí esperando que llegue un paquete de red.
    // Guarda los datos en 'buf' y la dirección del emisor en 'peer_addr'.
    ssize_t nread = recvfrom(sfd, buf, sizeof(buf) - 1, 0,
                             (struct sockaddr *) &peer_addr, &peer_addrlen);
    if (nread == -1)
        continue; // Si falla la lectura, ignoramos y volvemos arriba a esperar otro.

    buf[nread] = '\0'; // Aseguramos que lo leído termine en carácter nulo para poder usarlo como String en C.
    buf[strcspn(buf, "\r\n")] = '\0'; // TRUCO: Quitamos los saltos de línea molestos de netcat (\n o \r).

    // 2. GETNAMEINFO: Traduce la dirección binaria 'peer_addr' a texto legible (IP en 'host' y Puerto en 'service')
    s = getnameinfo((struct sockaddr *) &peer_addr, peer_addrlen, 
                    host, NI_MAXHOST, service, NI_MAXSERV, 
                    NI_NUMERICHOST | NI_NUMERICSERV);
    
    if (s == 0) {
        // [ZONA DE DEPURACIÓN 1]
        // Esto es meramente cosmético para el terminal del servidor. Solo sirve para que el profesor vea 
        // en tu pantalla quién se ha conectado.
        printf("Mensaje recibido desde %s:%s\n", host, service);
    }

    // =========================================================================
    // 3. [ZONA DE CÓDIGO DEL ENUNCIADO] (¡Aquí respondo a tu pregunta de dónde va el código!)
    // =========================================================================
    // El procesamiento del mensaje NO debe ir dentro del "if (s == 0)". Debe ir justo AQUÍ abajo.
    // ¿Por qué? Porque si 'getnameinfo' fallara por algún problema de DNS local en la máquina virtual,
    // el programa aun así DEBE procesar la solicitud del cliente. 'getnameinfo' es solo para imprimir.
    
    // Ejemplo de lógica del examen (Enero 2024 - Comprobar si existe un fichero):
    char respuesta[512];
    if (access(buf, F_OK) == 0) {
        snprintf(respuesta, sizeof(respuesta), "SI existe\n");
    } else {
        snprintf(respuesta, sizeof(respuesta), "NO existe\n");
    }

    // 4. SENDTO: Enviamos la respuesta de vuelta.
    // Usamos el mismo socket 'sfd', los datos de 'respuesta', y se los mandamos a 'peer_addr' (quien nos escribió).
    sendto(sfd, respuesta, strlen(respuesta), 0, (struct sockaddr *) &peer_addr, peer_addrlen);
    }
    close(sfd);
}
