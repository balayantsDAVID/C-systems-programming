#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void handler(int signum);

int main()
{
	sigset_t mask;
	sigemptyset(&mask);
	sigaddset(&mask, SIGUSR1);

	if (signal(SIGUSR1, handler) == SIG_ERR)
	{
		exit(1);
	}

	pid_t child1 = fork();
	if (child1 > 0)
	{
		pid_t child2 = fork();
		waitpid(child1, NULL, 0);
		if (child2 > 0)
		{
			waitpid(child2, NULL, 0);
		}
		else if (child2 == 0)
		{
			printf("I am child 2, my PID is: %d, my PPID is: %d\n", getpid(), getppid());
			kill(child1, SIGUSR1);
		}
		else
		{
			printf("Child 2 can't be forked!\n");
		}
	}
	else if (child1 == 0)
	{
		printf("I am child 1, my PID is: %d, my PPID is: %d\n", getpid(), getppid());
	}
	else
	{
		printf("Child 1 can't be forked!\n");
	}
}

void handler(int signum)
{
	printf("My PID is: %d, I've received SIGUSR1\n", getpid());
}
