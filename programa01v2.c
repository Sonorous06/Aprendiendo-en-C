#include <stdio.h>

double sumar(double valor1, double valor2);
double restar(double valor1, double valor2);
double multiplicar(double valor1, double valor2);
double dividir(double valor1, double valor2);

int main(void){

    double x= 0.0;
    double y = 0.0;
    char operador = '\0';
    double resultado = 0.0;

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
            resultado = sumar(x,y);
            break;
        case '-':
            resultado = restar(x,y);
            break;
        case '*':
            resultado = multiplicar(x,y);
            break;
        case '/':
            if (y != 0.0){
                resultado = dividir(x,y);    
            }else{
                printf("Error: no se puede dividir entre cero.\n");
                return 1;
            }
            
        break;
    default:
        break;
     }

        printf("%.2f %c %.2f = %.2f\n", x, operador, y, resultado);

    return 0;
}

double sumar(double x, double y){
    return x + y;
}
double restar(double x, double y){
    return x - y;
}
double multiplicar(double x, double y){
    return x * y;
}
double dividir(double x, double y){
    if(y == 0.0){
        printf("No se puede dividir entre 0\n");
        return 0.0;
    }
    return x / y;
}