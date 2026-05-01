#include <stdio.h>

int main()
{
    int number = 0;
    printf("Please input a number to check ARMSTRONGALITY)");
    scanf("%d", &number);

    int original_number = number;
    int armstrong = 0;
    int quantity_of_numbers = 0;

    if (number == 0)
    {
        quantity_of_numbers = 1;
    }
    else
    {
        int temp_number = number;
        while (temp_number != 0)
        {
            quantity_of_numbers++;
            temp_number /= 10;
        }
    }

    int temp_for_armstrong = number;
    while (temp_for_armstrong != 0)
    {
        int power = 1;
        int digit = temp_for_armstrong % 10;
        for (int i = 0; i < quantity_of_numbers; i++)
        {
            power = power * digit;
        }

        armstrong += power;
        temp_for_armstrong /= 10;
    }

    if (armstrong == original_number)
    {
        printf("YES!");
    }
    else
    {
        printf("NO!");
    }

    return 0;
}