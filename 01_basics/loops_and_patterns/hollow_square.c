#include <stdio.h>

int main()
{
    int num = 0;
    int count = 1;

    printf("Input a number to see the magic!\n");
    scanf("%d", &num);

    for (int i = 1; i <= num; i++)
    {
        for (int a = 1; a <= num; a++)
        {
            if (i == 1 || i == num)
            {
                printf("* ");
            }
            else if (a == 1 || a == num)
            {
                printf("* ");
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }
}