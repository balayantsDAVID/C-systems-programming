#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void my_custom_handler(int signum);
int quantity = 0;

int main()
{
    if (signal(SIGINT, my_custom_handler) == SIG_ERR)
    {
        exit(1);
    }

    while (1)
    {
        printf("Working...\n");
        sleep(2);
    }

    return 0;
}

void my_custom_handler(int signum)
{
    quantity++;
    printf("\nThe signal %d has been handeled!\n", signum);
    printf("\nThe signal has been handeled %d times!\n", quantity);
}