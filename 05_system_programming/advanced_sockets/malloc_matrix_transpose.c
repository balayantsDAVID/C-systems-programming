#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

void init_row(int *row, int size);

int main()
{
    int n = arc4random() % 5;
    int m = arc4random() % 5;

    if (n == 0)
    {
        n = arc4random() % 10;
    }
    if (m == 0)
    {
        m = arc4random() % 10;
    }
    if (n == m)
    {
        n = arc4random() % 10;
    }

    printf("N -> %d, M -> %d\n", n, m);

    int **memory;

    memory = (int **)malloc(sizeof(int *) * m);
    for (int i = 0; i < m; i++)
    {
        memory[i] = (int *)malloc(sizeof(int) * n);
        init_row(memory[i], n);
    }

    printf("\n REVERSED \n");

    int **memory1;
    memory1 = (int **)malloc(sizeof(int *) * n);
    for (int i = 0; i < n; i++)
    {
        memory1[i] = (int *)malloc(sizeof(int) * m);
        for (int j = 0; j < m; j++)
        {
            memory1[i][j] = memory[j][i];
            printf("%d ", memory1[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < m; i++)
    {
        free(memory[i]);
    }
    free(memory);

    for (int i = 0; i < n; i++)
    {
        free(memory1[i]);
    }
    free(memory1);
}

void init_row(int *row, int size)
{
    for (int i = 0; i < size; i++)
    {
        row[i] = arc4random() % 20;
        printf("%d ", row[i]);
    }
    printf("\n");
}
