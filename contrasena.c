#include <stdio.h>
#include <string.h> //para strlen
#include <ctype.h>  //para clasificar caracteres

int main(void)
{

    // caben 62 ('\n' y '\0')
    char contrasena[64] = {0};

    printf("Escribe una contrasena : ");

    if (fgets(contrasena, sizeof(contrasena), stdin) == NULL)
    {
        printf("No se pudo leer la contrasena\n");
        return 1;
    }

    //strlen cuenta lo que escribio el usuario (gato\n = 5)
    size_t longitud = strlen(contrasena);

    if (longitud > 0 && contrasena[longitud - 1] == '\n')
    {
        // \0 , significa , la cadena termino aqui , al ponerlo donde estaba el \n , la clave termina justo antes del enter
        contrasena[longitud - 1] = '\0';
    }

    printf("[%s] %zu\n", contrasena, strlen(contrasena));

    return 0;
}
