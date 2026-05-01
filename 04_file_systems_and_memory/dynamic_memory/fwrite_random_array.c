#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define SIZE 15

int main()
{
	FILE *file_wr = NULL;

	int arr[SIZE] = {};
	for (int i = 0; i < SIZE; ++i)
	{
		arr[i] = arc4random() % 100;
		printf("%d ", arr[i]);
	}
	printf("\n");

	file_wr = fopen("./numbers.txt", "wb");
	if (file_wr == NULL)
	{
		printf("Error creating file!\n");
		exit(1);
	}

	size_t writed_count = fwrite(arr, sizeof(int), SIZE, file_wr);
	if (writed_count < 0)
	{
		printf("Can't write elements!\n");
		exit(1);
	}

	fclose(file_wr);

	FILE *file_rd = NULL;
	file_rd = fopen("./numbers.txt", "rb");
	if (file_rd == NULL)
	{
		printf("Error opening file!\n");
		exit(1);
	}

	int arr_rd[SIZE] = {};
	size_t read_count = fread(arr_rd, sizeof(int), SIZE, file_rd);
	if (read_count < 0)
	{
		printf("Can't read elements!\n");
		exit(1);
	}

	for (int i = 0; i < SIZE; i++)
	{
		printf("%d ", arr_rd[i]);
	}
	printf("\n");

	fclose(file_rd);
}
