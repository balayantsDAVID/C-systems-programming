#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#define SIZE 1024

int main()
{
	int fd = open("/home/david/Desktop/bidDATA.txt", O_RDONLY);

	if (fd == -1)
	{
		printf("Error with open!\n");
		close(fd);
		exit(1);
	}

	char head[SIZE] = {};
	char tail[SIZE] = {};

	ssize_t head_read = read(fd, head, 5);
	if (head_read == -1)
	{
		printf("Error reading\n");
	}

	lseek(fd, -5, SEEK_END);
	ssize_t tail_read = read(fd, tail, 5);
	if (tail_read == -1)
	{
		printf("Error reading\n");
	}
	printf("Head: ");
	printf("%s\n", head);

	printf("Tail: ");
	printf("%s\n", tail);

	close(fd);
	return (0);
}
