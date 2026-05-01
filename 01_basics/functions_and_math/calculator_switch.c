#include <stdio.h>
int main()
{
    float num1 = 0;
    float num2 = 0;
    float result;
    char gorc;

    scanf("%f %c %f", &num1, &gorc, &num2);
    switch (gorc)
    {
    case '+':
        result = num1 + num2;
        break;

    case '-':
        result = num1 - num2;
        break;

    case '*':
        result = num1 * num2;
        break;

    case '/':
        result = num1 / num2;
        break;

    default:
        printf("Error");
        break;
    }

    printf("%.2f", result);
}