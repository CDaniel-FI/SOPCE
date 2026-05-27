#include <stdio.h>
#include "funciones.h"

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int cantidades[MAX_PRODUCTOS];
    float tiempos[MAX_PRODUCTOS];
    int recursos[MAX_PRODUCTOS];

    int n = 0;
    int opcion;

    do {
        printf("\n===== SOPCE =====\n");
        printf("1. Ingresar producto\n");
        printf("2. Mostrar productos\n");
        printf("3. Editar producto\n");
        printf("4. Eliminar producto\n");
        printf("5. Calcular produccion\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("\nEntrada invalida.\n");
            while(getchar() != '\n');
            opcion = 0;
        }

        switch(opcion) {
            case 1:
                ingresarProductos(nombres, cantidades, tiempos, recursos, &n);
                break;

            case 2:
                mostrarProductos(nombres, cantidades, tiempos, recursos, n);
                break;

            case 3:
                editarProducto(nombres, cantidades, tiempos, recursos, n);
                break;

            case 4:
                eliminarProducto(nombres, cantidades, tiempos, recursos, &n);
                break;

            case 5:
                calcularProduccion(cantidades, tiempos, recursos, n);
                break;

            case 6:
                printf("\nSaliendo del sistema...\n");
                break;

            case 0:
                break;

            default:
                printf("\nOpcion invalida.\n");
        }

    } while(opcion != 6);

    return 0;
}