#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

void handler(int signum);

int main()
{
    if (signal(SIGUSR1, handler) == SIG_ERR)
    {
        perror("Handler error!\n");
        exit(1);
    }

    if (signal(SIGUSR2, handler) == SIG_ERR)
    {
        perror("Handler error!\n");
        exit(1);
    }

    pid_t child1 = fork();
    if (child1 < 0)
    {
        perror("child1 error!\n");
        return 1;
    }
    else if (child1 == 0)
    {
        pause();
    }
    else if (child1 > 0)
    {
        pid_t child2 = fork();
        if (child2 < 0)
        {
            perror("child2 error!\n");
            return 1;
        }
        else if (child2 == 0)
        {
            pause();
        }
        else if (child2 > 0)
        {
            kill(child1, SIGUSR1);
            waitpid(child1, NULL, 0);
            kill(child2, SIGUSR2);
            waitpid(child2, NULL, 0);
        }
    }
}

void handler(int signum)
{
    switch (signum)
    {
    case SIGUSR1:
        printf("I'm %d, SIGUSR1 received, signal number %d\n", getpid(), signum);
        exit(1);
        break;

    case SIGUSR2:
        printf("I'm %d, SIGUSR2 received, signal number %d\n", getpid(), signum);
        exit(1);
        break;
    }
}