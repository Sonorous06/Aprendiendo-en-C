#include <stdio.h>

int main() {
    int c;

    for (int i = 1; i <= 3; i++) {
        printf("Intento %d - Escribe una letra: ", i);
        c = getchar();

        printf("Escribiste: %c\n\n", c);

        // Limpia el salto de línea (Enter) que queda en el búfer
        while (getchar() != '\n'); 
    }

    return 0;
}
