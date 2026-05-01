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
		printf("Parent (PID %d) forked Child 1 with PID: %d\n", getpid(), child1);
		pid_t child2 = fork();
		if (child2 > 0)
		{
			printf("Parent (PID %d) forked Child 2 with PID: %d\n", getpid(), child2);
		}
		else if (child2 == 0)
		{
			printf("Child 2 PGID was: %d\n", getpgid(getpid()));
			setpgid(getpid(), getpid());
			printf("Child 2 PGID is: %d\n", getpgid(getpid()));
		}
		else
		{
			printf("Child 2 can't be forked!\n");
		}
	}
	else if (child1 == 0)
	{
		printf("Child 1 PGID is: %d\n", getpgid(getpid()));
	}
	else
	{
		printf("Child 1 can't be forked!\n");
	}
}
