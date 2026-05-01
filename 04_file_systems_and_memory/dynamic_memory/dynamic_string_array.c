#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main()
{
	int count = 0;
	printf("Please input the count of the strings!\n");
	scanf("%d", &count);

	while (count <= 1)
	{
		printf("The count must be greater than 1!\t Please input again\n");
		scanf("%d", &count);
	}

	while (getchar() != '\n' && !feof(stdin))
		;

	char **arr = calloc(count, sizeof(char *));
	for (int i = 0; i < count; ++i)
	{
		char tmp[1024] = {};
		printf("Please input string %d:\n", i + 1);
		fgets(tmp, 1024, stdin);
		size_t size = strlen(tmp);
		if (size > 0 && tmp[size - 1] == '\n')
		{
			tmp[size - 1] = '\0';
			size--;
		}
		arr[i] = (char *)malloc(size + 1);
		strcpy(arr[i], tmp);
	}

	int greatest = 0;
	for (int i = 1; i < count; i++)
	{
		if (strlen(arr[i]) > strlen(arr[greatest]))
		{
			greatest = i;
		}
	}

	printf("The longest string is %s, with index %d\n", arr[greatest], greatest + 1);

	for (int i = 0; i < count; i++)
	{
		free(arr[i]);
	}

	free(arr);
}
