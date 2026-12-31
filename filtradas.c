#include <stdio.h>
#include <string.h> //para strlen

#include "cadenas.h"
#include "filtradas.h"

int estaFiltrada(char contrasena[])
{
    char copia[64] = {0};
    aMinusculas(contrasena, copia);
    FILE *archivo = fopen("filtradas.txt", "r");
    if (archivo == NULL)
    {
        printf("No se pudo abrir filtradas.txt\n");
        return 0;
    }

    char linea[64] = {0};
    char lineaMin[64] = {0};

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        quitarSaltoDeLinea(linea);
        aMinusculas(linea, lineaMin);

        // strcmp compara letra por letra de forma exacta
        // lineaMin se compara con copia , antes era linea con contrasena
        if (strcmp(lineaMin, copia) == 0)
        {
            fclose(archivo);
            return 1;
        }
    }

    fclose(archivo);
    return 0;
}