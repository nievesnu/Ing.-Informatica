/* Escribir un programa que bloquee las señales SIGINT y SIGTSTP. 
Después de bloquearlas el programa debe suspender su ejecución con sleep(3) un número de segundos 
que se obtendrán de la variable de entorno SLEEP_SECS  (que se debe definir y exportar en el shell  antes de ejecutar el binario). 
Al despertar, el proceso debe informar de si recibió la señal SIGINT y/o SIGTSTP. 
En este último caso, debe desbloquearla con lo que el proceso se detendrá y podrá ser reanudado en la shell 
(imprimir una cadena antes de finalizar el programa para comprobar este comportamiento).
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <bits/sigaction.h>
#include <asm/signal.h>

int sign1 = 0; //SIGINT
int sign2 = 0; //SIGTSTP

void handle_sign1(int signum){
    sign1 = 1; //recibida
}

void handle_sign2(int signum){
    sign2 = 1; //recibida
}

int main(){
    //registra las señales
    signal(SIGINT, handle_sign1);
    signal(SIGTSTP, handle_sign2);
    //crea conjunto
    sigset_t blk_set;

   sigemptyset(&blk_set);
   sigaddset(&blk_set, SIGINT);         /* Ctrl+C */
   sigaddset(&blk_set, SIGTSTP);        /* Ctrl+Z */

   if (sigprocmask(SIG_BLOCK, &block_set, NULL) == -1) {
        perror("sigprocmask");
        return 1;
    }   

    int seconds = atoi(env_secs);
    printf("Durmiendo %d segundos con señales bloqueadas...\n", seconds);
    sleep(seconds);
    
    printf("Desperté.\n");
    if (sign1) {
        printf("SIGINT recibida durante el sueño.\n");
    }
    if (sign2) {
        printf("SIGTSTP recibida durante el sueño.\n");

        // 7. Desbloquear SIGTSTP para que el proceso se detenga
        sigset_t unblock_set;
        sigemptyset(&unblock_set);          // inicializa conjunto vacío
        sigaddset(&unblock_set, SIGTSTP);   // añade solo SIGTSTP

        if (sigprocmask(SIG_UNBLOCK, &unblock_set, NULL) == -1) {
            perror("sigprocmask unblock");
            return 1;
        }

        printf("SIGTSTP desbloqueada, el proceso se detendrá si se recibió.\n");
    }

    // 8. Mensaje final
    printf("Programa finalizado.\n");

    return 0;

}