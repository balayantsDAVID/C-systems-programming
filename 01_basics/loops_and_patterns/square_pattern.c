#include <stdio.h>

int main()
{
    int num = 0;

    printf("Input a number to see the magic!\n");
    scanf("%d", &num);

    for (int i = 0; i < num; i++)
    {
        for (int a = 0; a < num; a++)
        {
            printf("* ");
        }

        printf("\n");
    }
}