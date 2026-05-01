#include <stdio.h>
int main()
{
    int number = 0;
    int power = 0;
    long long result = 1;

    printf("Please include the number\n");
    scanf("%d", &number);

    printf("Please include the pow\n");
    scanf("%d", &power);

    for (int i = 0; i < power; i++)
    {
        result *= number;
    }

    printf("%lld", result);

    return 0;
}