# Chuleta ASOR – Ejemplos Completos

## 1. VirtualBox y Topología de Red

### 1.1 Preparación y Configuración Básica

- **Eliminar máquinas virtuales anteriores:**

  ```bash
  rm -rf "$HOME/VirtualBox VMs/"
  ```

- **Importar la máquina virtual base:**  
  Navega mediante el explorador de archivos a `/mnt/DiscoVMs/ASOR` y haz doble clic en el fichero `ASOR-FE.ova`.

- **Configurar la topología con vtopol:**  
  Por ejemplo, para una topología con dos máquinas y un router:

  ```bash
  vtopol --prefix vm --netprefix net \
    machine1 0 0 \
    machine2 0 1 \
    machine3router 0 0 1 1
  ```

### 1.2 Verificación de la Configuración

- **Mostrar interfaces y direcciones IP:**

  ```bash
  ip address
  ```

- **Visualizar la tabla de rutas:**

  ```bash
  ip route      # IPv4
  ip -6 route   # IPv6
  ```

- **Verificar la conectividad (usando ping):**

  ```bash
  ping -R -c 3 192.168.0.x      # Ejemplo IPv4
  ping6 -c 3 fd00:1:1:b::x      # Ejemplo IPv6
  ```

---

## 2. Configuración de Red y NAT

### 2.1 Configuración de NAT (SNAT) para IPv4

- **Habilitar el reenvío de paquetes:**

  ```bash
  sysctl -w net.ipv4.ip_forward=1
  ```

- **Configurar iptables para NAT:**

  ```bash
  iptables -t nat -A POSTROUTING -s 192.168.0.0/24 -o enp0s8 -j MASQUERADE
  ```

### 2.2 Anuncio de Prefijos en IPv6 con FRRouting

- **Ejemplo de configuración en el fichero de Zebra (o FRR):**  
  Edita el archivo `/etc/frr/zebra.conf` y agrega:

  ```conf
  !
  interface enp0s8
   ipv6 nd ra-interval 10
   ipv6 nd prefix FD00:1:1:B::/64
  !
  ```

---

## 3. Ejemplos Completos en C

### 3.1 Ejemplo: Servidor UDP para Verificar la Existencia de un Archivo  
_Guarda este código como `ej2.c`._

```c
/* ej2.c - Servidor UDP que verifica si un fichero existe */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/stat.h>

#define BUF_SIZE 100

int main(int argc, char *argv[]) {
    if(argc != 3){
        fprintf(stderr, "Uso: %s <direccion> <puerto>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    const char *addr = argv[1];
    int port = atoi(argv[2]);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    
    struct sockaddr_in servaddr, cliaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(addr);
    servaddr.sin_port = htons(port);
    
    if(bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    char buffer[BUF_SIZE];
    socklen_t len = sizeof(cliaddr);
    
    while (1) {
        memset(buffer, 0, BUF_SIZE);
        int n = recvfrom(sockfd, buffer, BUF_SIZE-1, 0,
                         (struct sockaddr *)&cliaddr, &len);
        if (n < 0) {
            perror("recvfrom");
            continue;
        }
        // Eliminar '\n' final si existe
        if(buffer[n-1] == '\n')
            buffer[n-1] = '\0';
        
        struct stat st;
        char response[50];
        if(stat(buffer, &st) == 0) {
            snprintf(response, sizeof(response), "SI existe");
        } else {
            snprintf(response, sizeof(response), "NO existe");
        }
        sendto(sockfd, response, strlen(response), 0,
               (struct sockaddr *)&cliaddr, len);
    }
    
    close(sockfd);
    return 0;
}
```

### 3.2 Ejemplo: Comunicación entre Procesos con Pipe y Señales  
_Guarda este código como `ej3.c`._

```c
/* ej3.c - Comunicación entre procesos usando una pipe y señales */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define PIPE_READ  0
#define PIPE_WRITE 1

int pipefd[2];

void sigusr1_handler(int signum) {
    char mensaje = 'a';
    write(pipefd[PIPE_WRITE], &mensaje, 1);
}

int main() {
    if(pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }
    
    pid_t pid = fork();
    if(pid < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    
    if(pid == 0) { // Proceso hijo
        char buf;
        read(pipefd[PIPE_READ], &buf, 1);
        printf("[%d] Leído '%c' de la tubería\n", getpid(), buf);
        exit(0);
    } else { // Proceso padre
        signal(SIGUSR1, sigusr1_handler);
        printf("[%d] Esperando señal SIGUSR1...\n", getpid());
        pause(); // Espera a que llegue la señal SIGUSR1
        
        int status;
        wait(&status);
        printf("[%d] Hijo terminó con código: %d\n", getpid(), WEXITSTATUS(status));
    }
    return 0;
}
```

### 3.3 Ejemplo: Servidor TCP que Devuelve la Dirección del Cliente  
_Guarda este código como `tcp_server.c`._

```c
/* tcp_server.c - Servidor TCP que envía la dirección IP del cliente */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char *argv[]){
    if(argc != 3){
        fprintf(stderr, "Uso: %s <direccion> <puerto>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    const char *addr = argv[1];
    int port = atoi(argv[2]);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0){
        perror("socket");
        exit(EXIT_FAILURE);
    }
    
    struct sockaddr_in servaddr, cliaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(addr);
    servaddr.sin_port = htons(port);
    
    if(bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0){
        perror("bind");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    listen(sockfd, 5);
    socklen_t clilen = sizeof(cliaddr);
    
    while(1) {
        int connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if(connfd < 0){
            perror("accept");
            continue;
        }
        char clientIP[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &cliaddr.sin_addr, clientIP, sizeof(clientIP));
        printf("Conexión desde %s\n", clientIP);
        
        // Echo: Enviar la dirección IP al cliente en cada mensaje recibido
        char buffer[100];
        int n;
        while((n = read(connfd, buffer, sizeof(buffer)-1)) > 0) {
            buffer[n] = '\0';
            write(connfd, clientIP, strlen(clientIP));
        }
        close(connfd);
    }
    close(sockfd);
    return 0;
}
```

---

## 4. Otras Utilidades y Comandos Clave

- **Consultar la información de un usuario (su home, etc.):**

  ```bash
  getent passwd <usuario>
  ```

- **Verificar el valor _nice_ de un proceso:**

  ```bash
  ps -o pid,ni -p <PID>
  ```

- **DNS y comandos de BIND:**  
  Para configurar VM1 como servidor DNS, se usan ficheros como `named.conf` y el fichero de zona. Por ejemplo:

  ```bash
  cat /etc/named.conf
  cat /var/named/examenasor.zone
  dig MX examenasor.es
  ```