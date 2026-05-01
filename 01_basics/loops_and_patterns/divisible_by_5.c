#include <stdio.h>

int main()
{
    int a = 0;
    int b = 0;
    int count;

    printf("Please input number a!\n");
    scanf("%d", &a);

    printf("Please input number b!\n");
    scanf("%d", &b);

    for (int i = a; i <= b; i++)
    {
        if (i % 5 == 0)
        {
            count++;
        }
        else
        {
            continue;
        }
    }

    printf("The count is %d\n", count);

    return 0;
}