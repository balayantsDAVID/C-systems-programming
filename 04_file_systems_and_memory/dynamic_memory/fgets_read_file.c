#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main()
{
	FILE *file;
	file = fopen("./data.txt", "r");

	if (file == NULL)
	{
		printf("Error opening file!\n");
		exit(1);
	}

	char buffer[65] = {};
	int buffer_err = 0;

	while (fgets(buffer, sizeof(buffer), file) != NULL)
	{
		printf("%s", buffer);
	}

	fclose(file);
}
