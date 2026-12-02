#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s comando1 comando2\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int fd[2]; // fd[0] es para leer, fd[1] para escribir

    if (/* <-- completa aquí: crea la tubería */) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = /* <-- completa aquí: crea un nuevo proceso */;

    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Proceso hijo
        printf("Hijo: %d\n", /* <-- completa aquí: imprime PID hijo */);

        // Redirigir salida estándar al extremo de escritura de la tubería

        // Cerrar extremos no usados
        close(fd[0]);
        close(fd[1]);

        // Ejecutar primer comando

        // Si falla execlp
        perror("execlp hijo");
        exit(EXIT_FAILURE);
    } else {
        // Proceso padre
        printf("Padre: %d\n", /* <-- completa aquí: imprime PID padre */);

        // Redirigir entrada estándar al extremo de lectura de la tubería

        // Cerrar extremos no usados
        close(fd[0]);
        close(fd[1]);

        // Ejecutar segundo comando

        // Si falla execlp
        perror("execlp padre");
        exit(EXIT_FAILURE);
    }

    return 0;
}
