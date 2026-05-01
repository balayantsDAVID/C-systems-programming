#include <stdio.h>

int main()
{

    int n = 0;
    printf("Please input a number for rows of the matrix:\n");
    scanf("%d", &n);

    int m = 0;
    printf("Please input a number for columns of the matrix:\n");
    scanf("%d", &m);

    int matrix[n][m];
    int max_values[n];

    for (int i = 0; i < n; i++)
    {
        for (int a = 0; a < m; a++)
        {
            printf("Please input a number for column: %d - row: %d\n", i + 1, a + 1);
            scanf("%d", &matrix[i][a]);
        }
    }

    for (int i = 0; i < n; i++)
    {
        int value = matrix[i][0];
        for (int a = 0; a < m; a++)
        {
            if (matrix[i][a] >= value)
            {
                value = matrix[i][a];
            }
        }
        max_values[i] = value;
    }

    printf("Maximum value in each row\n");
    for (int i = 0; i < n; i++)
    {
        printf("Maximum of row %d is: %d\n", i + 1, max_values[i]);
    }
}