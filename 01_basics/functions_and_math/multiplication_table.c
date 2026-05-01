#include <stdio.h>

void Multiply(int number);

int main()
{
    int number = 0;
    printf("Input a number\n");
    scanf("%d", &number);

    Multiply(number);
}

void Multiply(int number)
{
    for (int i = 0; i < 10; i++)
    {
        int result = 0;
        result = number * (i + 1);
        printf("%d * %d = %d\n", number, i + 1, result);
    }
}