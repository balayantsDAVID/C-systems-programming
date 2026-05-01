#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
	FILE *file;
	file = fopen("./log.txt", "a+");

	if (file == NULL)
	{
		printf("Error opening file!\n");
		exit(1);
	}
	else
	{
		printf("log.txt has been successfuly created/opened!\n");
	}

	int err = 0;
	char buffer[] = {"Printing new text...\n"};

	err = fprintf(file, buffer);
	if (err == -1)
	{
		printf("Error reading file!\n");
	}

	if (fflush(file) < 0)
	{
		printf("Error with ffushing!\n");
	}
	else
	{
		printf("fflushed successfully!\n");
	}

	fclose(file);
}
