#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Uso: %s comando1 comando2\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    int fd[2];
    if(pipe(fd)){
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    
    if(fork < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid = 0)
    {
        printf("Hijo: %d\n", pid);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execlp(argv[3], argv[3], argv[4], NULL);
        perror("execlp hijo");
        exit(EXIT_FAILURE);
    }else {
        printf("Padre: %d\n", pid);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        close(fd[1]);
        execlp(argv[1], argv[1], argv[2], NULL);
        perror("execlp padre");
        exit(EXIT_FAILURE);
    }
       
    wait(NULL);
    return 0;
}