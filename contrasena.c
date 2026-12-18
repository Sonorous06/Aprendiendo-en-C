#include <stdio.h>
#include <string.h> //para strlen
#include <ctype.h>  //para clasificar caracteres

int main(void)
{

    // caben 62 ('\n' y '\0')
    char contrasena[64] = {0};

    // variables de contadores
    int mayus = 0;
    int minus = 0;
    int numeros = 0;
    int simbolos = 0;
    int espacios = 0;

    // variable para medir la puntuacion
    int puntos = 0;

    printf("Escribe una contrasena : ");

    if (fgets(contrasena, sizeof(contrasena), stdin) == NULL)
    {
        printf("No se pudo leer la contrasena\n");
        return 1;
    }

    // strlen cuenta lo que escribio el usuario (gato\n = 5)
    size_t longitud = strlen(contrasena);

    if (longitud > 0 && contrasena[longitud - 1] == '\n')
    {
        // \0 , significa , la cadena termino aqui , al ponerlo donde estaba el \n , la clave termina justo antes del enter
        contrasena[longitud - 1] = '\0';
    }

    longitud = strlen(contrasena);

    for (size_t i = 0; i < longitud; i++)
    {
        // si es mayuscula
        if (isupper((unsigned char)contrasena[i]))
        {
            mayus++;
        }
        // si es minuscula
        else if (islower((unsigned char)contrasena[i]))
        {
            minus++;
        }
        // si es numero
        else if (isdigit((unsigned char)contrasena[i]))
        {
            numeros++;
        }
        // si es simbolo
        else if (ispunct((unsigned char)contrasena[i]))
        {
            simbolos++;
        }
        else if (isspace((unsigned char)contrasena[i]))
        {
            espacios++;
        }
    }
    printf("Contrasena : %s\n", contrasena);
    printf("Longitud : %zu\n", strlen(contrasena));
    printf("Mayuscula : %d\n", mayus);
    printf("Minuscula : %d\n", minus);
    printf("Numeros : %d\n", numeros);
    printf("Simbolos : %d\n", simbolos);
    printf("Espacios :%d\n", espacios);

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

    if (puntos <= 2)
    {
        printf("tu clave es DEBIL\n");
        printf("Puntos 0/2 : %d\n", puntos);
    }
    else if (puntos <= 4)
    {
        printf("tu clave es MEDIA\n");
        printf("Puntos 3/4 : %d\n", puntos);
    }
    else
    {
        printf("tu clave es FUERTE\n");
        printf("Puntos 5/6 : %d\n", puntos);
    }

    return 0;
}
