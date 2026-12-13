#include <stdio.h>

int main(void){

    double x= 0.0;
    double y = 0.0;
    char operador = '\0';
    double resultado = 0.0;
    int valido = 1;

    printf("Ingresa el primer numero : ");
     if ( scanf("%lf", &x) != 1){
        printf("El valor X no es un numero\n");
        return 1;
    }

    printf("Ingresa el operador que deseas (+, -, * o /): ");
    if (scanf(" %c", &operador) != 1 || (operador != '+' && operador != '-' && operador != '*' && operador != '/')) {
        printf("Operador no valido.\n");
        return 1;
    }

    printf("Ingresa el segundo numero : ");
     if ( scanf("%lf", &y) != 1){
        printf("El valor Y no es un numero\n");
        return 1;
    }

    switch (operador){
        case '+':
            resultado = x + y;
            break;
        case '-':
            resultado = x - y;
            break;
        case '*':
            resultado = x * y;
            break;
        case '/':
            if(y != 0.0){
                resultado = x / y;
            }else{
                printf("Error: no se puede dividir entre cero.\n");
                return 1;
            }
        break;
    default:
        break;
     }

     if (valido) {
        printf("%.2f %c %.2f = %.2f\n", x, operador, y, resultado);
    }

    return 0;
}
