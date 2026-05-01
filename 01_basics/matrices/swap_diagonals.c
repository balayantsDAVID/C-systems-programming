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

    int tmp = 0;
    int tiv = -1;

    for (int i = 0; i < number; i++)
    {
        tmp = arr[i][i];
        arr[i][i] = arr[i][i + number + tiv];
        arr[i][i + number + tiv] = tmp;
        tiv -= 2;
    }

    for (int i = 0; i < columns; i++)
    {
        for (int a = 0; a < rows; a++)
        {
            printf("%d ", arr[i][a]);
        }
        printf("\n");
    }

    return 0;
}