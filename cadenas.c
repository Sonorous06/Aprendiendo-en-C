#include <stdio.h>   // getchar, EOF
#include <string.h>  // strlen
#include <ctype.h>   // isspace, tolower
#include "cadenas.h" // mis prototipos

void quitarSaltoDeLinea(char contrasena[])
{
    // strlen cuenta lo que escribio el usuario (gato\n = 5)
    size_t longitud = strlen(contrasena);

    if (longitud > 0 && contrasena[longitud - 1] == '\n')
    {
        // \0 , significa , la cadena termino aqui , al ponerlo donde estaba el \n , la clave termina justo antes del enter
        contrasena[longitud - 1] = '\0';
    }
}

void aMinusculas(char origen[], char destino[])
{
    // punteros
    char *o = origen;
    char *d = destino;

    // sigue mientras el dedo que lee no llegue al fin de origen
    while (*o != '\0') 
    {
        // "en la casa donde apunta d, guarda lo que está a la derecha del =
        *d = tolower((unsigned char)*o);
        o++; //
        d++; // los dos dedos avanzan a la casa siguiente
    }

    // destino[longitud] = '\0';	cuenta posiciones desde el inicio (necesita strlen)
    // para cerrar la cadena , pero lo que se guarda a la derecha es '\0'
    *d = '\0';
}

void quitarEspacio(char contrasena[])
{
    size_t longitud = strlen(contrasena);

    // mientras quede texto y el ultimo caracter sea espacio
    while (longitud > 0 && isspace((unsigned char)contrasena[longitud - 1]))
    {
        // Cortamos la cadena en esa posición
        contrasena[longitud - 1] = '\0';
        longitud--; // Retrocedemos una posición para revisar el carácter anterior
    }
}

void limpiarBuffer(void)
{
    int ch;
    do
    {
        ch = getchar();
    } while (ch != '\n' && ch != EOF);
}