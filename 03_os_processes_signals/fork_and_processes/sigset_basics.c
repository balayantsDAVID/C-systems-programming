#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>

int main()
{
	sigset_t signals;

	if (sigemptyset(&signals) == 0)
	{
		printf("The sigset is empty\n");
	}
	else
	{
		printf("The sigset is not empty!\n");
		exit(1);
	}

	if (sigaddset(&signals, SIGINT) == 0)
	{
		printf("The SIGINT is added to sigset!\n");
	}
	else
	{
		printf("SIGINT is not added to sigset!\n");
		exit(1);
	}

	if (sigismember(&signals, SIGINT) == 1)
	{
		printf("SIGINT doesn't belongs to sigset\n");
	}
	else
	{
		printf("SIGINT belongs to sigset\n");
	}

	if (sigismember(&signals, SIGTERM) == 0)
	{
		printf("SIGTERM belongs to sigset\n");
	}
	else
	{
		printf("SIGTERM doesn't belong to sigset\n");
	}

	printf("The programm is over!\n");
	exit(0);
}
