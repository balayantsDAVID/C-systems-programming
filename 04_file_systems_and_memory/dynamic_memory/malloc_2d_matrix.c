#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void init_array(int *arr, int size);

int main()
{
	int row = 0;
	printf("Input a number for ROW!\n");
	scanf("%d", &row);

	while (row <= 1)
	{
		printf("ROW must be greater than 1!\t Please input the number again!\n");
		scanf("%d", &row);
	}

	int column = 0;
	printf("Input a number for COLUMN!\n");
	scanf("%d", &column);

	while (column <= 1)
	{
		printf("COLUMN must be greater than 1!\t Please input the number again!\n");
		scanf("%d", &column);
	}

	int **memory = (int **)malloc(row * sizeof(int *));
	for (int i = 0; i < row; ++i)
	{
		memory[i] = (int *)malloc(column * sizeof(int));
		printf("The elements of ROW_%d are: ", i + 1);
		init_array(memory[i], column);
		free(memory[i]);
	}
	free(memory);
	return 0;
}

void init_array(int *arr, int size)
{
	for (int i = 0; i < size; ++i)
	{
		arr[i] = arc4random() % 100;
		printf("%d ", arr[i]);
	}
	printf("\n");
}
