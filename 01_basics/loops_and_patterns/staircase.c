#include <stdio.h>

int main()
{
    int num = 0;
    int count = 1;

    printf("Input a number to see the magic!\n");
    scanf("%d", &num);

    for (int i = 1; i <= num; i++)
    {
        for (int a = 1; a <= i; a++)
        {
            if (count > num)
            {
                break;
            }
            printf("%d ", count);
            count++;
        }
        printf("\n");

        if (count > num)
        {
            break;
        }
    }

    return 0;
}