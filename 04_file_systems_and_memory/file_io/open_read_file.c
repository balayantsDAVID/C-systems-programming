#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main()
{
	int fd = open("/home/david/Desktop/nat.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Error file\n");
	}

	char text[50] = {};
	ssize_t read_cnt = read(fd, text, sizeof(text));
	if (read_cnt == -1)
	{
		printf("Error while reading!\n");
		close(fd);
		exit(1);
	}

	printf("%s\n", text);
	close(fd);
}
