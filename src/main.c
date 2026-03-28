#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include "sucursal.h"

struct {
    pid_t pid;
    char ciudad[100];
} tabla_sucursales[100];

int total_salas = 0;

void manejador_sigchld(int sig) {
    (void)sig; // Silenciamos el aviso de parámetro sin uso
    int estado;
    pid_t pid_hijo;

    // Captura inmediata de hijos finalizados (Reto) [cite: 188, 189]
    while ((pid_hijo = waitpid(-1, &estado, WNOHANG)) > 0) {
        for (int i = 0; i < total_salas; i++) {
            if (tabla_sucursales[i].pid == pid_hijo) {
                printf("\n[RETO] Sala '%s' (PID: %d) ha cerrado.", 
                        tabla_sucursales[i].ciudad, pid_hijo);
                
                if (WIFEXITED(estado)) {
                    int codigo = WEXITSTATUS(estado); // Obtenemos código de exit [cite: 102, 103]
                    if (codigo == 0) printf(" Estado: LLENA.\n");
                    else printf(" Estado: CON ASIENTOS LIBRES.\n");
                }
                fflush(stdout);
                break;
            }
        }
    }
}

int main() {
    char nombre_ciudad[100];
    int capacidad;
    
    signal(SIGCHLD, manejador_sigchld); // Registro de señal 

    printf("Gestor maestro de sucursales.\n");

    while (1) {
        printf("Introduce nombre de la ciudad (o 'salir'): ");
        if (scanf("%s", nombre_ciudad) != 1) break;

        if (strcmp(nombre_ciudad, "salir") == 0) {
            printf("Esperando a que las salas cierren...\n");
            while (wait(NULL) > 0); // Espera final [cite: 20, 26]
            break;
        }

        printf("Introduce capacidad para %s: ", nombre_ciudad);
        if (scanf("%d", &capacidad) != 1) continue;

        pid_t nuevo_pid = crea_sucursal(nombre_ciudad, capacidad);
        if (nuevo_pid > 0) {
            tabla_sucursales[total_salas].pid = nuevo_pid;
            strcpy(tabla_sucursales[total_salas].ciudad, nombre_ciudad);
            total_salas++;
            printf("[Maestro] Sucursal lanzada (PID: %d).\n", nuevo_pid);
        }
    }
    return 0;
}
