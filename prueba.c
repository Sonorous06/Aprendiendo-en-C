#include <stdio.h>

int main() {
    int a = 8;
    int b = -8;
    int cero = 0;

    printf("8.0 / 0.0  = %d\n", a / cero);
    printf("-8.0 / 0.0 = %d\n", b / cero);
    printf("0.0 / 0.0  = %d\n", cero / cero);

    return 0;
}
