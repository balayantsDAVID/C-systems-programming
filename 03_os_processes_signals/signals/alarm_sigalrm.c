#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int signum);

int main()
{
    if (signal(SIGALRM, handler) == SIG_ERR)
    {
        exit(1);
    }

    printf("The programm is running!\n");
    alarm(7);

    while (1)
    {
        for (int i = 0; i < 100; i++)
        {
            printf("%d\n", i + 1);
            sleep(1);
        }
    }
}

void handler(int signum)
{
    printf("The time is over...!\n");
    exit(0);
}