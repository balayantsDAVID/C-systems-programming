#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int main()
{
	int fd = open("/home/david/Desktop/nat.txt", O_WRONLY | O_CREAT, 777);
	if (fd == -1)
	{
		perror("open");
		return 1;
	}
	char text[50] = {};
	printf("Please input a text\n");
	scanf("%s", text);

	write(fd, text, sizeof(text));

	close(fd);
	return 0;
}
