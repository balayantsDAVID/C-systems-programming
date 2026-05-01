#include <stdio.h>

int get_number();
int reverse_number(int num);
int check_polydrome(int num);

int main()
{
    int number = get_number();
    int polydrome = check_polydrome(number);
    int reversed = 0;
    int reversed_step = 0;

    if (polydrome != 0)
    {
        while (polydrome != 0)
        {
            reversed = reverse_number(number);
            reversed_step++;
            printf("%d + %d = %d\n", number, reversed, number + reversed);
            number += reversed;
            polydrome = check_polydrome(number);
        }

        printf("The number has been reversed and added %d times!\n", reversed_step);
    }
    else
    {
        printf("The original number is polydrome!\n");
    }

    return 0;
}

int get_number()
{
    int num = 0;
    printf("Please input a number please!\n");
    scanf("%d", &num);

    return num;
}

int reverse_number(int num)
{
    int reversed_number = 0;
    int character = 0;

    while (num != 0)
    {
        character = num % 10;
        reversed_number = reversed_number * 10 + character;
        num /= 10;
    }

    return reversed_number;
}

int check_polydrome(int num)
{
    int original_number = num;
    int reversed_number = reverse_number(num);
    int polydrome_flag = 0;

    if (original_number == reversed_number)
    {
        polydrome_flag = 0;
    }
    else
    {
        polydrome_flag = 1;
    }

    return polydrome_flag;
}