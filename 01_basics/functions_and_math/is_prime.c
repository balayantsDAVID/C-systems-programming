#include <stdio.h>

int get_number();
int prime_number(int number);

int main()
{
    int number = get_number();

    int prime_flag = prime_number(number);

    if (prime_flag == 0)
    {
        printf("The number %d is a prime number!\n", number);
    }
    else
    {
        printf("Not a prime number!\n");
    }

    return 0;
}

int get_number()
{
    int num = 0;

    printf("Please input the number to check primarity!\n");
    scanf("%d", &num);

    return num;
}

int prime_number(int num)
{
    int flag = 0;

    if (num <= 1)
    {
        flag = 1;
    }
    else
    {
        for (int i = 2; i < num - 1; i++)
        {
            if (num % i == 0)
            {
                flag = 1;
                break;
            }
        }
    }

    return flag;
}