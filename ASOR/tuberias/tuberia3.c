#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Uso: %s comando1 argumento1 comando2 argumento2\n", argv[0]);
        exit(EXIT_FAILURE);
    }

   int fd[2];
   if (pipe(fd))
   {
    perror("pipe");
    exit(EXIT_FAILURE);
   }
    
    pid_t pid1, pid2; 
    pid1 = fork();
    
    if(pid1 < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid1 == 0)
    {
        printf("Hijo1: %d\n", pid1);

        dup2(fd[1],STDOUT_FILENO);
        close(fd[1]);
        close(fd[0]);

        execlp(argv[1], argv[1], argv[2], NULL);
        perror("execlp comando1");
        exit(EXIT_FAILURE);

    }

    pid2 = fork();
    
    if(pid2 < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid2 == 0)
    {
        printf("Hijo2: %d\n", pid2);

        dup2(fd[0],STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);

        execlp(argv[3], argv[3], argv[4], NULL);
        perror("execlp comando2");
        exit(EXIT_FAILURE);

    }

    //proceso padre
    close(fd[1]);
    close(fd[0]);
    
    int status1, status2;
    waitpid(pid1, &status1, 0);
    waitpid(pid2, &status2, 0);
    printf("Proceso 1 (PID %d) finalizó con código de salida %d\n", pid1, WEXITSTATUS(status1));
    printf("Proceso 2 (PID %d) finalizó con código de salida %d\n", pid2, WEXITSTATUS(status2));

    return 0;
}