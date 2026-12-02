/*Declarar variables globales para contar SIGINT y SIGTSTP.

Crear funciones manejadoras para cada señal.

Registrar las funciones con signal().

Bucle que espera hasta que la suma de las señales sea 10.

Al salir del bucle, imprimir el resultado.
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Contadores de señales
int sigint_count = 0;
int sigtstp_count = 0;

// Manejador de SIGINT (Ctrl+C)
void handle_sigint(int signum) {
    sigint_count++;
}

// Manejador de SIGTSTP (Ctrl+Z)
void handle_sigtstp(int signum) {
    sigtstp_count++;
}

int main() {
    // Registrar los manejadores de señales
    signal(SIGINT, handle_sigint);
    signal(SIGTSTP, handle_sigtstp);

    // Esperar hasta que se reciban 10 señales
    while (sigint_count + sigtstp_count < 10) {
        pause(); // Espera a que llegue una señal
    }

    // Mostrar resultado
    printf("10 señales recibidas: %d SIGINT y %d SIGTSTP\n", sigint_count, sigtstp_count);

    return 0;
}
