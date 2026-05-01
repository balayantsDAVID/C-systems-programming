#include <stdio.h>

int sum(int number);

int main()
{
    int number;
    int summ = 0;

    printf("Please input a number to get the summ of numbers\n");
    scanf("%d", &number);

    summ = sum(number);

    printf("%d\n", summ);
}

int sum(int number)
{
    int SumOfDigits = 0;

    if (number == 0)
    {
        return 0;
    }
    if (number < 0)
    {
        number = -number;
    }

    while (number != 0)
    {
        SumOfDigits += number % 10;
        number /= 10;
    }

    return SumOfDigits;
}