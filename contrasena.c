#include <stdio.h>
#include <string.h> //para strlen
#include <ctype.h>  //para clasificar caracteres
#include <math.h>   // para operaciones matematicas

// CONTADORES...
// Imagina que mayus es una casa, y dentro de ella hay un número escrito: el 0.
// Sin puntero (como sumar): le das a la función una foto de la casa.
// Puede rayar la foto todo lo que quiera, pero la casa no cambia.
// Con puntero: le das a la función la dirección de la casa.
// Así puede ir a la casa y cambiar el número que hay dentro.
// Eso es lo que necesitas: que la función vaya a las casas de main y cambie los contadores.

void mostrarVeredicto(int puntos);
void quitarSaltoDeLinea(char contrasena[]);
int calcularPuntos(size_t longitud, int mayus, int minus, int numeros, int simbolos);
void contarCaracteres(char contrasena[], int *mayus, int *minus, int *numeros, int *simbolos, int *espacios);
double calcularEntropia(size_t longitud, int mayus, int minus, int numeros, int simbolos);
int estaFiltrada(char contrasena[]);
void aMinusculas(char origen[], char destino[]);
void quitarEspacio(char contrasena[]);
void limpiarBuffer(void);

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

void limpiarBuffer(void)
{
    int ch;
    do
    {
        ch = getchar();
    } while (ch != '\n' && ch != EOF);
}