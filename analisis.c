#include <stddef.h>
#include <stdio.h>   // printf
#include <ctype.h>   // isupper, islower, isdigit, ispunct, isspace
#include <math.h>    // log2

# include "analisis.h"

// FUNCIONES
void mostrarVeredicto(int puntos)
{
    if (puntos <= 2)
    {
        printf("tu clave es DEBIL\n");
    }
    else if (puntos <= 4)
    {
        printf("tu clave es MEDIA\n");
    }
    else
    {
        printf("tu clave es FUERTE\n");
    }
}





int calcularPuntos(size_t longitud, int mayus, int minus, int numeros, int simbolos)
{
    int puntos = 0;

    if (longitud >= 8)
    {
        puntos++;
    }
    if (longitud >= 12)
    {
        puntos++;
    }
    if (mayus >= 1)
    {
        puntos++;
    }
    if (minus >= 1)
    {
        puntos++;
    }
    if (numeros >= 1)
    {
        puntos++;
    }
    if (simbolos >= 1)
    {
        puntos++;
    }
    return puntos;
}

// la entropia es una cantidad , cuantas combinaciones hay que probar , expresada como potencia de 2
// mientras mas bits mas dificil y cada bit extra duplica la dificultad
double calcularEntropia(size_t longitud, int mayus, int minus, int numeros, int simbolos)
{
    int alfabeto = 0;

    // en palabras , si hay al menos una mayuscula , se tiene que probar las 26 mayusculas
    if (mayus >= 1)
    {
        alfabeto += 26;
    }
    if (minus >= 1)
    {
        alfabeto += 26;
    }
    if (numeros >= 1)
    {
        alfabeto += 10;
    }
    if (simbolos >= 1)
    {
        alfabeto += 32;
    }

    // log(0) es infinito negativo , se creo el if para evitarlo
    if (alfabeto == 0)
    {
        return 0.0;
    }

    double entropia = longitud * log2(alfabeto);
    return entropia;
}

void contarCaracteres(char contrasena[], int *mayus, int *minus, int *numeros, int *simbolos, int *espacios)
{
    // PUNTEROOOS
    //  p es una direccion de memoria , el papel con la direccion escrita
    char *p = contrasena;

    // la condicion se lee como 'mientras lo que hay donde apunta p no sea el fin de la cadena'
    while (*p != '\0')
    {
        // si es mayuscula
        if (isupper((unsigned char)*p))
        {
            // Mayus ya no es un numero , es la direccion del contador
            // mayus++;   ---> ya no sirve , sumaria 1 a la direccion , no al contador
            (*mayus)++;
        }
        // si es minuscula
        else if (islower((unsigned char)*p))
        {
            (*minus)++;
        }
        // si es numero
        else if (isdigit((unsigned char)*p))
        {
            (*numeros)++;
        }
        // si es simbolo
        else if (ispunct((unsigned char)*p))
        {
            (*simbolos)++;
        }
        else if (isspace((unsigned char)*p))
        {
            (*espacios)++;
        }
        p++;
    }
}