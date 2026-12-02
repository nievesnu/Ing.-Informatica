/*fork() – Para crear un proceso hijo.

pipe() – Para crear una tubería sin nombre.

dup2() – Para redirigir entradas/salidas estándar.

execvp() – Para ejecutar comandos externos.

wait() – Para que el padre espere al hijo (opcional en este caso, pero buena práctica).*/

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

    int fd[2]; // fd[0]: lectura, fd[1]: escritura
    
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Proceso hijo
        printf("Hijo: %d\n", getpid());

        // Redirige stdout a la escritura de la tubería
        dup2(fd[1], STDOUT_FILENO);

        // Cierra los extremos que no se usan
        close(fd[0]);
        close(fd[1]);

        // Ejecutar el primer comando
        execlp(argv[1], argv[1], NULL);

        // Si execlp falla
        perror("execlp hijo");
        exit(EXIT_FAILURE);
    } else {
        // Proceso padre
        printf("Padre: %d\n", getpid());

        // Redirige stdin a la lectura de la tubería
        dup2(fd[0], STDIN_FILENO);

        // Cierra los extremos que no se usan
        close(fd[0]);
        close(fd[1]);

        // Ejecutar el segundo comando
        execlp(argv[2], argv[2], NULL);

        // Si execlp falla
        perror("execlp padre");
        exit(EXIT_FAILURE);
    }

    return 0;
}