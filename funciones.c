#include <stdio.h>
#include "funciones.h"
#include "validaciones.h"

int compararCadenas(char a[], char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return 0;
        i++;
    }

    if (a[i] == '\0' && b[i] == '\0')
        return 1;

    return 0;
}

void copiarCadena(char destino[], char origen[]) {
    int i = 0;

    while (origen[i] != '\0') {
        destino[i] = origen[i];
        i++;
    }

    destino[i] = '\0';
}

int buscarProducto(char nombres[][MAX_NOMBRE], int n, char buscado[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (compararCadenas(nombres[i], buscado))
            return i;
    }

    return -1;
}

void ingresarProductos(char nombres[][MAX_NOMBRE], int cantidades[],
                       float tiempos[], int recursos[], int *n) {

    if (*n >= MAX_PRODUCTOS) {
        printf("\nNo se pueden ingresar mas productos.\n");
        return;
    }

    printf("\nIngrese nombre del producto:\n");
    scanf(" %[^\n]", nombres[*n]);

    while (!validarNombre(nombres[*n])) {
        printf("\nNombre invalido.\n");
        printf("Ingrese nuevamente el nombre:\n");
        scanf(" %[^\n]", nombres[*n]);
    }

    if (buscarProducto(nombres, *n, nombres[*n]) != -1) {
        printf("\nEl producto ya existe.\n");
        return;
    }

    printf("\nIngrese cantidad demandada:\n");
    scanf("%d", &cantidades[*n]);

    while (!validarEnteroPositivo(cantidades[*n])) {
        printf("\nCantidad invalida.\n");
        printf("Ingrese nuevamente la cantidad:\n");
        scanf("%d", &cantidades[*n]);
    }

    printf("\nIngrese tiempo por unidad (horas):\n");
    scanf("%f", &tiempos[*n]);

    while (!validarRealPositivo(tiempos[*n])) {
        printf("\nTiempo invalido.\n");
        printf("Ingrese nuevamente el tiempo:\n");
        scanf("%f", &tiempos[*n]);
    }

    printf("\nIngrese recursos por unidad:\n");
    scanf("%d", &recursos[*n]);

    while (!validarEnteroPositivo(recursos[*n])) {
        printf("\nRecurso invalido.\n");
        printf("Ingrese nuevamente los recursos:\n");
        scanf("%d", &recursos[*n]);
    }

    (*n)++;
    printf("\nProducto registrado correctamente.\n");
}

void mostrarProductos(char nombres[][MAX_NOMBRE], int cantidades[],
                      float tiempos[], int recursos[], int n) {
    int i;

    if (n == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }

    printf("\n--- LISTA DE PRODUCTOS ---\n");

    for (i = 0; i < n; i++) {
        printf("\nProducto %d\n", i + 1);
        printf("Nombre: %s\n", nombres[i]);
        printf("Cantidad: %d\n", cantidades[i]);
        printf("Tiempo por unidad (horas): %.2f\n", tiempos[i]);
        printf("Recursos por unidad: %d\n", recursos[i]);
    }
}

void editarProducto(char nombres[][MAX_NOMBRE], int cantidades[],
                    float tiempos[], int recursos[], int n) {

    char buscado[MAX_NOMBRE];
    int pos;

    if (n == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }

    printf("\nIngrese el nombre del producto a editar:\n");
    scanf(" %[^\n]", buscado);

    pos = buscarProducto(nombres, n, buscado);

    if (pos == -1) {
        printf("\nProducto no encontrado.\n");
        return;
    }

    printf("\nNuevo nombre:\n");
    scanf(" %[^\n]", nombres[pos]);

    while (!validarNombre(nombres[pos])) {
        printf("\nNombre invalido.\n");
        printf("Ingrese nuevamente el nombre:\n");
        scanf(" %[^\n]", nombres[pos]);
    }

    printf("\nNueva cantidad:\n");
    scanf("%d", &cantidades[pos]);

    while (!validarEnteroPositivo(cantidades[pos])) {
        printf("\nCantidad invalida.\n");
        printf("Ingrese nuevamente la cantidad:\n");
        scanf("%d", &cantidades[pos]);
    }

    printf("\nNuevo tiempo por unidad:\n");
    scanf("%f", &tiempos[pos]);

    while (!validarRealPositivo(tiempos[pos])) {
        printf("\nTiempo invalido.\n");
        printf("Ingrese nuevamente el tiempo (horas):\n");
        scanf("%f", &tiempos[pos]);
    }

    printf("\nNuevos recursos por unidad:\n");
    scanf("%d", &recursos[pos]);

    while (!validarEnteroPositivo(recursos[pos])) {
        printf("\nRecurso invalido.\n");
        printf("Ingrese nuevamente los recursos:\n");
        scanf("%d", &recursos[pos]);
    }

    printf("\nProducto editado correctamente.\n");
}

void eliminarProducto(char nombres[][MAX_NOMBRE], int cantidades[],
                      float tiempos[], int recursos[], int *n) {

    char buscado[MAX_NOMBRE];
    int pos, i;

    if (*n == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }

    printf("\nIngrese el nombre del producto a eliminar:\n");
    scanf(" %[^\n]", buscado);

    pos = buscarProducto(nombres, *n, buscado);

    if (pos == -1) {
        printf("\nProducto no encontrado.\n");
        return;
    }

    for (i = pos; i < (*n - 1); i++) {
        copiarCadena(nombres[i], nombres[i + 1]);
        cantidades[i] = cantidades[i + 1];
        tiempos[i] = tiempos[i + 1];
        recursos[i] = recursos[i + 1];
    }

    (*n)--;

    printf("\nProducto eliminado correctamente.\n");
}

void calcularProduccion(int cantidades[], float tiempos[],
                        int recursos[], int n) {

    int i;
    float tiempoTotal = 0;
    int recursosTotales = 0;
    float tiempoDisponible;
    int recursosDisponibles;

    if (n == 0) {
        printf("\nNo hay productos registrados.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        tiempoTotal += cantidades[i] * tiempos[i];
        recursosTotales += cantidades[i] * recursos[i];
    }

    printf("\nTiempo total requerido(horas): %.2f\n", tiempoTotal);
    printf("Recursos totales requeridos: %d\n", recursosTotales);

    printf("\nIngrese tiempo disponible:\n");
    scanf("%f", &tiempoDisponible);

    while (!validarRealPositivo(tiempoDisponible)) {
        printf("\nTiempo invalido.\n");
        printf("Ingrese nuevamente el tiempo(horas):\n");
        scanf("%f", &tiempoDisponible);
    }

    printf("\nIngrese recursos disponibles:\n");
    scanf("%d", &recursosDisponibles);

    while (!validarEnteroPositivo(recursosDisponibles)) {
        printf("\nRecurso invalido.\n");
        printf("Ingrese nuevamente los recursos:\n");
        scanf("%d", &recursosDisponibles);
    }

    if (tiempoTotal <= tiempoDisponible &&
        recursosTotales <= recursosDisponibles)
        printf("\nLa fabrica puede cumplir con la demanda.\n");
    else
        printf("\nLa fabrica NO puede cumplir con la demanda.\n");
}