#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void init_array(int *arr, int size);
int get_sum(int *arr, int size);

int main()
{
	int count = 0;
	printf("Please input the count of the numbers!\n");
	scanf("%d", &count);

	while (count <= 1)
	{
		printf("Count must be greater than 1!\t Please input the number again!\n");
		scanf("%d", &count);
	}

	int *memory = (int *)malloc(count * sizeof(int));

	init_array(memory, count);
	printf("The sum of the array is %d!\n", get_sum(memory, count));

	free(memory);
}
void init_array(int *arr, int size)
{
	printf("Random numbers of array are: ");
	for (int i = 0; i < size; ++i)
	{
		arr[i] = arc4random() % 100;
		printf("%d ", arr[i]);
	}
	printf("\n");
}

int get_sum(int *arr, int size)
{
	int sum = 0;
	for (int i = 0; i < size; ++i)
	{
		sum += arr[i];
	}

	return sum;
}
