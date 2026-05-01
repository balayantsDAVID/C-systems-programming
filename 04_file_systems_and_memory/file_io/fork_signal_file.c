#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>
#define SIZE 1024

void handler(int signum);

int main()
{
	pid_t child1 = fork();
	if (child1 > 0)
	{
		int fd = open("/home/david/Desktop/new.txt", O_WRONLY | O_TRUNC | O_CREAT, 777);
		printf("%d\n", fd);
		if (fd == -1)
		{
			printf("Error O_CREAT\n");
			close(fd);
			exit(1);
		}

		char text_write[SIZE] = {};
		printf("Please input a text\n");
		scanf("%[^\n]", text_write);

		ssize_t write_err = write(fd, text_write, strlen(text_write));
		if (write_err == -1)
		{
			printf("Error writing!\n");
			exit(1);
		}

		kill(child1, SIGUSR1);

		waitpid(child1, NULL, 0);
	}
	else if (child1 == 0)
	{
		if (signal(SIGUSR1, handler) == SIG_ERR)
		{
			exit(1);
		}

		pause();

		int fd1 = open("/home/david/Desktop/new.txt", O_RDONLY);
		if (fd1 == -1)
		{
			printf("Error O_RDONLY!\n");
		}

		char text_read[SIZE] = {0};
		ssize_t read_err = read(fd1, text_read, sizeof(text_read) - 1);
		if (read_err == -1)
		{
			printf("Error reading!\n");
		}

		printf("READ: ");
		printf("%s\n", text_read);
		exit(0);
	}
	else
	{

		printf("Error forking child!\n");
		exit(1);
	}
}

void handler(int signum)
{
	printf("SIGUSR1 detected!\n");
}
