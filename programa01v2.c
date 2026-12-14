#include <stdio.h>

double sumar(double valor1, double valor2);
double restar(double valor1, double valor2);
double multiplicar(double valor1, double valor2);
double dividir(double valor1, double valor2);
void limpiarBuffer(void);

int main(void)
{

    double x = 0.0;
    double y = 0.0;
    char operador = '\0';
    double resultado = 0.0;

    // variable para poder elegir opcion
    int opcion = 1;

    do
    {
        printf("===CALCULADORA ===\n");
        printf("1. Calcular\n");
        printf("2. Salir\n");
        printf("Elige una opcion : ");

        int leidos = scanf("%d", &opcion);

        if (leidos == EOF)
        {
            printf("Bye\n");
            return 0;
        }

        if (leidos != 1)
        {
            printf("Opcion no valida\n");
            limpiarBuffer();
            continue;
        }

        if (opcion == 1)
        {
            printf("Ingresa el primer numero : ");
            if (scanf("%lf", &x) != 1)
            {
                printf("El valor X no es un numero\n");
                limpiarBuffer();
                continue;
            }

            printf("Ingresa el operador que deseas (+, -, * o /): ");
            if (scanf(" %c", &operador) != 1 || (operador != '+' && operador != '-' && operador != '*' && operador != '/'))
            {
                printf("Operador no valido.\n");
                limpiarBuffer();

                continue;
            }

            printf("Ingresa el segundo numero : ");
            if (scanf("%lf", &y) != 1)
            {
                printf("El valor Y no es un numero\n");
                limpiarBuffer();
                continue;
            }

            switch (operador)
            {
            case '+':
                resultado = sumar(x, y);
                break;
            case '-':
                resultado = restar(x, y);
                break;
            case '*':
                resultado = multiplicar(x, y);
                break;
            case '/':
                if (y != 0.0)
                {
                    resultado = dividir(x, y);
                }
                else
                {
                    printf("Error: no se puede dividir entre cero.\n");
                    continue;
                }
                break;
            default:
                break;
            }

            printf("%.2f %c %.2f = %.2f\n", x, operador, y, resultado);
        }

    } while (opcion != 2);
    printf("Bye\n");
    return 0;
}

double sumar(double x, double y)
{
    return x + y;
}
double restar(double x, double y)
{
    return x - y;
}
double multiplicar(double x, double y)
{
    return x * y;
}
double dividir(double x, double y)
{
    if (y == 0.0)
    {
        printf("No se puede dividir entre 0\n");
        return 0.0;
    }
    return x / y;
}

void limpiarBuffer(void)
{
    int ch;
    do
    {
        ch = getchar();
    } while (ch != '\n' && ch != EOF);
}