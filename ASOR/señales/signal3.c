#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <asm/signal.h>

// Variables globales para contar señales
int sig1 = 0;          // SIGUSR1
int alarm = 1;

// Manejador 
void handle_sig1(int signum) {
    sig1= 1; //ha llegado señal
}

// Manejador para SIGTSTP
void handle_alarm(int signum) {
    alarm=1;// ha saltado la alarma
}

int main(int argc, char *argv[]) {
    if (argc !=2)
    {
        fprintf(stderr, "Uso: %s segundos_espera\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int wait_seconds = atoi(argv[1]);
    if (wait_seconds <= 0) {
        fprintf(stderr, "El tiempo de espera debe ser positivo.\n");
        exit(EXIT_FAILURE);
    }
    
    // Configurar máscaras de señales
    sigset_t mask, oldmask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGALRM);
    sigaddset(&mask, SIGUSR1);

    // Bloquear SIGALRM y SIGUSR1 antes de instalar manejadores para evitar condiciones de carrera
    if (sigprocmask(SIG_BLOCK, &mask, &oldmask) == -1) {
        perror("sigprocmask");
        exit(EXIT_FAILURE);
    }

    // Registrar manejador para Señal 
    signal(SIGUSR1, handle_sig1);
    // Registrar manejador para alarma
    signal(SIGALRM, handle_alarm);

    alarm(wait_seconds);
    

    // Mostrar resultado
    printf("10 señales recibidas: %d SIGINT y %d SIGTSTP\n", sigint_count, sigtstp_count);
    return 0;
}
