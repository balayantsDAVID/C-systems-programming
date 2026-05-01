#include <stdio.h>

int main()
{
    int number = 0;

    printf("Please input a number for square matrix:\n");
    scanf("%d", &number);

    int rows = number;
    int columns = number;

    int arr[rows][columns];

    for (int i = 0; i < columns; i++)
    {
        for (int a = 0; a < rows; a++)
        {
            printf("Please input a number for column: %d - row: %d\n", i + 1, a + 1);
            scanf("%d", &arr[i][a]);
        }
    }

    printf("The numbers of the secondary diagonal are:\n");
    for (int i = 0; i < rows; i++)
    {
        for (int a = columns - 1; a >= 0; a--)
        {
            if (i + a == number - 1)
            {
                printf("%d ", arr[i][a]);
            }
        }
    }
}