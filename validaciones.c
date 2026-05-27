#include <stdio.h>
#include "validaciones.h"

int validarNombre(char nombre[]) {
    int i = 0;
    int tieneLetra = 0;

    if (nombre[0] == '\0')
        return 0;

    while (nombre[i] != '\0') {

        if ((nombre[i] >= 'A' && nombre[i] <= 'Z') ||
            (nombre[i] >= 'a' && nombre[i] <= 'z')) {
            tieneLetra = 1;
        }
        else if (nombre[i] != ' ') {
            return 0;
        }

        i++;
    }

    return tieneLetra;
}

int validarEnteroPositivo(int valor) {
    if (valor > 0)
        return 1;

    return 0;
}

int validarRealPositivo(float valor) {
    if (valor > 0)
        return 1;

    return 0;
}