#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Variables globales para contar señales
int sigint_count = 0;          // <-- cuenta SIGINT (Ctrl+C)
int sigtstp_count = 0;         // <-- cuenta SIGTSTP (Ctrl+Z)

// Manejador para SIGINT
void handle_sigint(int signum) {
    sigint_count++;
}

// Manejador para SIGTSTP
void handle_sigtstp(int signum) {
    sigtstp_count++;// <-- incrementa contador SIGTSTP
}

int main() {
    // Registrar manejador para SIGINT
    // <-- usa signal() con SIGINT y handle_sigint
    signal(SIGINT, handle_sigint);
    // Registrar manejador para SIGTSTP
    // <-- usa signal() con SIGTSTP y handle_sigtstp
    signal(SIGTSTP, handle_sigtstp);

    // Bucle principal: espera hasta recibir 10 señales
    int suma = sigint_count + sigtstp_count;
    while (suma < 10) {
        pause();// <-- espera pasiva con pause()
    }

    // Mostrar resultado
    printf("10 señales recibidas: %d SIGINT y %d SIGTSTP\n", sigint_count, sigtstp_count);
    return 0;
}
