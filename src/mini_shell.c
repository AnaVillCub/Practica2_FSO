#include "mini_shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sala.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Error: Argumentos insuficientes.\n");
        return -1;
    }

    char *ciudad = argv[1];
    int capacidad = atoi(argv[2]);

    if (crea_sala(capacidad) == -1) {
        printf("Error al crear la sala en %s.\n", ciudad);
        return -1;
    }

    char comando[100];
    int parametro;

    printf("Sucursal %s (Capacidad: %d)\n", ciudad, capacidad);
    printf("Comandos: reserva <id>, libera <id>, estado_asiento <num>, estado_sala, cerrar_sala\n");

    while (1) {
        printf("\n%s> ", ciudad);
        fflush(stdout);

        if (scanf("%s", comando) <= 0) break;

        // COMANDO: RESERVA
        if (strcmp(comando, "reserva") == 0) {
            if (scanf("%d", &parametro) == 1) {
                int asiento = reserva_asiento(parametro);
                if (asiento == -1) printf("No hay asientos libres o ID inválido.\n");
                else printf("Asiento %d reservado.\n", asiento);
            }

        // COMANDO: LIBERA (por ID de persona o asiento según tu implementación de sala.h)
        } else if (strcmp(comando, "libera") == 0) {
            if (scanf("%d", &parametro) == 1) {
                int resultado = libera_asiento(parametro); 
                if (resultado == -1) printf("Error al liberar o asiento ya libre.\n");
                else printf("Asiento liberado correctamente.\n");
            }

        // COMANDO: ESTADO_ASIENTO
        } else if (strcmp(comando, "estado_asiento") == 0) {
            if (scanf("%d", &parametro) == 1) {
                int estado = estado_asiento(parametro);
                if (estado == 0) printf("Asiento %d: libre.\n", parametro);
                else if (estado > 0) printf("Asiento %d: ocupado por persona %d.\n", parametro, estado);
                else printf("Asiento %d: error o fuera de rango.\n", parametro);
            }

        // COMANDO: ESTADO_SALA
        } else if (strcmp(comando, "estado_sala") == 0) {
            printf("Capacidad: %d | Ocupados: %d | Libres: %d\n", 
                    capacidad_sala(), asientos_ocupados(), asientos_libres());

        // COMANDO: CERRAR_SALA (RETO)
        } else if (strcmp(comando, "cerrar_sala") == 0) {
            int libres = asientos_libres();
            elimina_sala();
            printf("Cerrando sucursal de %s...\n", ciudad);
            
            // RETO: Informar al padre mediante el código de salida [cite: 187]
            // 0 si está llena, 1 si tiene huecos
            if (libres == 0) exit(0); 
            else exit(1);

        } else {
            printf("Comando desconocido: %s\n", comando);
            while (getchar() != '\n'); // Limpiar buffer
        }
    }
    return 0;
}
