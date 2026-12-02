#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Uso: %s nice, archivo salida, programa y argumentos\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int nice_val = atoi(argv[1]);
    char *output_file = argv[2];
    char **prog_args = &argv[3];
    
    pid_t pid = fork();
    
    if(pid < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0)
    {

        if (nice(nice_val) == -1 && errno != 0) {
            perror("nice");
            exit(EXIT_FAILURE);
        }

        int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            perror("open");
            exit(EXIT_FAILURE);
        }

        printf("Hijo: %d\n", pid);
        
        if (dup2(fd, STDOUT_FILENO) < 0) {
            perror("dup2");
            close(fd);
            exit(EXIT_FAILURE);
        }
        close(fd);

        execvp(prog_args[0], prog_args);

        // Si exec falla
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    //proceso padre
    int status;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        exit(EXIT_FAILURE);
    }

    // Mostrar información sobre finalización del hijo
    if (WIFEXITED(status)) {
        printf("El proceso %d terminó normalmente con código de salida %d\n", pid, WEXITSTATUS(status));
    } else {
        printf("El proceso %d no terminó normalmente\n", pid);
    }

    return 0;
}