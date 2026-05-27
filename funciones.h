#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 30

void ingresarProductos(char nombres[][MAX_NOMBRE], int cantidades[],
                       float tiempos[], int recursos[], int *n);

void mostrarProductos(char nombres[][MAX_NOMBRE], int cantidades[],
                      float tiempos[], int recursos[], int n);

void editarProducto(char nombres[][MAX_NOMBRE], int cantidades[],
                    float tiempos[], int recursos[], int n);

void eliminarProducto(char nombres[][MAX_NOMBRE], int cantidades[],
                      float tiempos[], int recursos[], int *n);

void calcularProduccion(int cantidades[], float tiempos[],
                        int recursos[], int n);

int buscarProducto(char nombres[][MAX_NOMBRE], int n, char buscado[]);
int compararCadenas(char a[], char b[]);
void copiarCadena(char destino[], char origen[]);

#endif