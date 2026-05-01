#include <stdio.h>

int main()
{
    int number = 0;

    printf("Please input a number for square matrix:\n");
    scanf("%d", &number);

    int rows = number;
    int columns = number;
    int sum = 0;

    int arr[rows][columns];

    for (int i = 0; i < columns; i++)
    {
        for (int a = 0; a < rows; a++)
        {
            printf("Please input a number for column: %d - row: %d\n", i + 1, a + 1);
            scanf("%d", &arr[i][a]);
        }
    }

    for (int i = 0; i < columns; i++)
    {
        for (int a = 0; a < rows; a++)
        {
            if (i == a)
            {
                sum += arr[i][a];
            }
        }
    }

    printf("Main diagonal's elemets' summ is %d\n", sum);
}