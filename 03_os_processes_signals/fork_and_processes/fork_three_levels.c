#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void handler(int signum);

int main()
{

	pid_t child1 = fork();
	if (child1 > 0)
	{
		printf("I am parent, my PID is: %d, my PPID is: %d, my GID is: %d\n", getpid(), getppid(), getpgid(getpid()));
		pid_t child2 = fork();
		if (child2 > 0)
		{
			pid_t child3 = fork();
			if (child3 > 0)
			{
				sleep(1);
				killpg(getpgid(getpid()), SIGUSR2);
				waitpid(child1, NULL, 0);
				waitpid(child2, NULL, 0);
				waitpid(child3, NULL, 0);
			}
			else if (child3 == 0)
			{
				printf("I am Child 3, my PID is: %d, my PPID is: %d, my GID was: %d\n", getpid(), getppid(), getpgid(getpid()));
				setpgid(getpid(), getpid());
				printf("I am Child 3, my PID is: %d, my PPID is: %d, my GID became: %d\n", getpid(), getppid(), getpgid(getpid()));
				usleep(50000);
				printf("I’m not in that group! (Child 3, PID=%d)\n\n", getpid());
				exit(0);
			}
			else
			{
				printf("Child 3 can't ba forked!\n");
			}
		}
		else if (child2 == 0)
		{
			if (signal(SIGUSR2, handler) == SIG_ERR)
			{
				exit(1);
			}
			printf("I am Child 2, my PID is: %d, my PPID is: %d, my GID is: %d\n", getpid(), getppid(), getpgid(getpid()));
			pause();
		}
		else
		{
			printf("Child 2 can't be forked!\n");
		}
	}
	else if (child1 == 0)
	{
		if (signal(SIGUSR2, handler) == SIG_ERR)
		{
			exit(1);
		}
		printf("I am Child 1, my PID is: %d, my PPID is: %d, my GID is: %d\n", getpid(), getppid(), getpgid(getpid()));
		pause();
	}
	else
	{
		printf("Child 1 can't be forked!\n");
	}

	return 0;
}

void handler(int signum)
{
	printf("Child received SIGUSR2, PID=%d, PGID=%d\n", getpid(), getpgid(0));
	exit(0);
}
