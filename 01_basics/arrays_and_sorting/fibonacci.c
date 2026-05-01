#include <stdio.h>

int main()
{
    int number = 0;
    printf("Please input the index of the number:\n");
    scanf("%d", &number);

    int first = 0;
    int second = 1;
    int next_number;

    if (number < 0)
    {
        printf("The index must be a non-negative number.\n");
        return 1;
    }

    if (number == 0)
    {
        printf("The Fibonacci number at index 0 is: 0\n");
        return 0;
    }

    if (number == 1)
    {
        printf("The Fibonacci number at index 1 is: 1\n");
        return 0;
    }

    for (int i = 2; i <= number; i++)
    {
        next_number = first + second;
        first = second;
        second = next_number;
    }

    printf("The Fibonacci number at index %d is: %d\n", number, second);

    return 0;
}