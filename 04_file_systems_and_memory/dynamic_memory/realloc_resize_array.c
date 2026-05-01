#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void init_array(int *arr, int size);

int main()
{
	int size = 0;
	printf("Input size!\n");
	scanf("%d", &size);

	while (size <= 1)
	{
		printf("SIZE must be greater than 1!\t Please input the number again!\n");
		scanf("%d", &size);
	}

	int *memory = (int *)malloc(size * sizeof(int));
	printf("Array with size:%d is: ", size);
	init_array(memory, size);

	int new_size = 0;
	printf("Please input new size!\n");
	scanf("%d", &new_size);

	while (new_size == size)
	{
		printf("New size must be different from old size\n");
		scanf("%d", &new_size);
	}

	int *new_memory = realloc(memory, new_size * sizeof(int));
	free(memory);

	printf("New array with size:%d is: ", new_size);
	init_array(new_memory, new_size);

	free(new_memory);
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
