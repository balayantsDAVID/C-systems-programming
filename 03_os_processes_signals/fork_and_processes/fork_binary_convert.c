#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void binary(int num);

int main()
{
    int number = 0;

    printf("Input a decimal number:\n");
    scanf("%d", &number);

    printf("Binary number:\n");
    binary(number);

    return 0;
}

void binary(int num)
{
    if (num == 0)
    {
        printf("0");
        return;
    }

    int bits[32] = {};
    int i = 0;

    while (num > 0)
    {
        bits[i] = num % 2;
        num /= 2;
        i++;
    }

    for (int j = i - 1; j >= 0; j--)
    {
        printf("%d", bits[j]);
    }

    printf("\n");
}