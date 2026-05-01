#include <stdio.h>

int main()
{
    int num = 0;
    int result = 1;

    printf("Please input a number\n");
    scanf("%d", &num);

    for (int i = 1; i <= num; i++)
    {
        result *= i;
    }

    printf("%d\n", result);
}