#include <stdio.h>
#include <string.h> //para strlen
#include "cadenas.h"
#include "analisis.h"
#include "filtradas.h"

// CONTADORES...
// Imagina que mayus es una casa, y dentro de ella hay un número escrito: el 0.
// Sin puntero (como sumar): le das a la función una foto de la casa.
// Puede rayar la foto todo lo que quiera, pero la casa no cambia.
// Con puntero: le das a la función la dirección de la casa.
// Así puede ir a la casa y cambiar el número que hay dentro.
// Eso es lo que necesitas: que la función vaya a las casas de main y cambie los contadores.

int main(void)
{
    // caben 62 ('\n' y '\0')
    char contrasena[64] = {0};

    // variable para elegir opcion
    int opcion = 1;

    do
    {
        // variables de contadores
        int mayus = 0;
        int minus = 0;
        int numeros = 0;
        int simbolos = 0;
        int espacios = 0;

        // variable para medir la puntuacion
        int puntos = 0;

        printf("=== ANALIZADOR DE CONTRASENAS ===\n");
        printf("1. Analizar una contrasena\n");
        printf("2. Salir\n");
        printf("Elige una opcion : ");

        int leidos = scanf("%d", &opcion);
        limpiarBuffer();

        if (leidos == EOF)
        {
            printf("Bye\n");
            return 0;
        }

        if (leidos != 1)
        {
            printf("Opcion no valida\n");
            continue;
        }

        if (opcion == 1)
        {
            printf("Escribe una contrasena : ");

            if (fgets(contrasena, sizeof(contrasena), stdin) == NULL)
            {
                printf("No se pudo leer la contrasena\n");
                continue;
            }

            if (strchr(contrasena, '\n') == NULL)
            {
                printf("Contrasena demasiado larga (maximo 62 caracteres)\n");
                limpiarBuffer();
                continue;
            }

            quitarSaltoDeLinea(contrasena);
            quitarEspacio(contrasena);
            int filtrada = estaFiltrada(contrasena);

            size_t longitud = strlen(contrasena);

            contarCaracteres(contrasena, &mayus, &minus, &numeros, &simbolos, &espacios);

            printf("Contrasena : %s\n", contrasena);
            printf("Longitud : %zu\n", strlen(contrasena));
            printf("Mayuscula : %d\n", mayus);
            printf("Minuscula : %d\n", minus);
            printf("Numeros : %d\n", numeros);
            printf("Simbolos : %d\n", simbolos);
            printf("Espacios :%d\n", espacios);

            puntos = calcularPuntos(longitud, mayus, minus, numeros, simbolos);

            double entropia = calcularEntropia(longitud, mayus, minus, numeros, simbolos);

            printf("Entropia : %.1f bits\n", entropia);

            if (filtrada == 1)
            {
                printf("ATENCION Esta contrasena aparece en una lista de filtradas\n");
                puntos = 0;
            }

            printf("Puntos : %d/6\n", puntos);
            mostrarVeredicto(puntos);
        }
        else if (opcion == 2)
        {
            printf("Bye\n");
            return 0;
        }
        else
        {
            printf("Opcion no valida\n");
        }
    } while (opcion != 2);
    return 0;
}


