#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main()
{
	pid_t child1 = fork();
	if (child1 > 0)
	{
		pid_t child2 = fork();
		if (child2 > 0)
		{
			waitpid(child1, NULL, 0);
			waitpid(child2, NULL, 0);
		}
		else if (child2 == 0)
		{
			execlp("/bin/date", "date", NULL);
		}
		else
		{
			printf("Child 2 can't be forked!\n");
		}
	}
	else if (child1 == 0)
	{
		execlp("/bin/ls", "ls", NULL);
	}
	else
	{
		printf("Child 1 can't be forked!\n");
	}
}
