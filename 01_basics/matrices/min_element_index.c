#include<stdio.h>

int main(){

    int rows = 0;
    printf("Please input a number for rows of the matrix:\n");
    scanf("%d", &rows);

    int columns = 0;
    printf("Please input a number for columns of the matrix:\n");
    scanf("%d", &columns);

    int arr[rows][columns];

    for (int i = 0; i < rows; i++)
    {
        for (int a = 0; a < columns; a++)
        {
            printf("Please input a number for column: %d - row: %d\n", i+1, a+1);
            scanf("%d", &arr[i][a]);            
        }
    }

    int low_m = 0;
    int low_n = 0;
    int low = arr[0][0];

        for (int i = 0; i < rows; i++)
    {
        for (int a = 0; a < columns; a++)
        {
            if (arr[i][a] < low)
            {
                low = arr[i][a];
                low_n = i;
                low_m = a;
            }
            
        }
    }

    printf("The lowest element is %d: column - %d, row - %d\n", low, low_n, low_m);

    return 0;
}