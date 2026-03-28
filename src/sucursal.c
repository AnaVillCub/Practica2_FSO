//
// Created by paula on 23/03/2026.
//

#include "sucursal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>


pid_t crea_sucursal(const char* ciudad, int capacidad) {
  pid_t pid = fork();
  if (pid < 0) {
    perror("Error al crear el proceso hijo");
	return -1;
  }

  // En src/sucursal.c, dentro de la función crea_sucursal
  if (pid == 0) {
      char cap_str[10];
      sprintf(cap_str, "%d", capacidad);

      // IMPORTANTE: Usamos "./bin/mini_shell" porque el MAESTRO se ejecuta desde la raíz
      execlp("gnome-terminal", "gnome-terminal", "--wait", "--", "./bin/mini_shell", ciudad, cap_str, NULL);
      
      perror("Error al ejecutar gnome-terminal");
      exit(1);
  }
  return pid;
}

