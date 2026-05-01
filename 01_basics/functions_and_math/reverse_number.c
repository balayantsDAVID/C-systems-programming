#include <stdio.h>
int main()
{
    int number = 0;
    int result = 0;
    int bajanum;
    scanf("%d", &number);

    while (number != 0)
    {
        int bajanum = number % 10;
        result = result * 10 + bajanum;
        number /= 10;
    }

    printf("%d", result);
}