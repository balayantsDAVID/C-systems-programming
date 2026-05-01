#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void handler(int signum);

int main()
{
    if (signal(SIGINT, handler) == SIG_ERR)
    {
        exit(1);
    }

    if (signal(SIGTERM, handler) == SIG_ERR)
    {
        exit(1);
    }

    if (signal(SIGUSR1, handler) == SIG_ERR)
    {
        exit(1);
    }

    printf("Program is running. Ready to receive signals.\n");
    while (1)
    {
        sleep(1);
    }

    return 0;
}

void handler(int signum)
{
    switch (signum)
    {
    case SIGINT:
        printf("The signal %d_(SIGINT) was delayed!\n", signum);
        break;
    case SIGTERM:
        printf("The signal %d_(SIGTERM) wasn't delayed!\n", signum);
        break;
    case SIGUSR1:
        printf("The signal %d_(SIGUSR1) was detected!\n", signum);
        break;
    default:
        printf("Correct signal wasn't deteced!\n");
        break;
    }
}