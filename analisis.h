#ifndef ANALISIS_H
#define ANALISIS_H

#include <stddef.h>

void mostrarVeredicto(int puntos);
int calcularPuntos(size_t longitud, int mayus, int minus, int numeros, int simbolos);
void contarCaracteres(char contrasena[], int *mayus, int *minus, int *numeros, int *simbolos, int *espacios);
double calcularEntropia(size_t longitud, int mayus, int minus, int numeros, int simbolos);

#endif