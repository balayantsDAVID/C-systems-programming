#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

long long calculate_factorial(int n)
{
    if (n < 0)
    {
        return 0;
    }

    long long result = 1;
    for (int i = 2; i <= n; i++)
    {
        result *= i;
    }

    return result;
}

int main()
{
    int number_send = arc4random() % 20;
    int number_received = 0;
    int fds[2] = {};
    if (pipe(fds) == -1)
    {
        perror("Error creating pipe!\n");
        exit(1);
    }

    pid_t child1 = fork();

    if (child1 > 0)
    {
        close(fds[0]);
        printf("Parent sending %d!\n", number_send);
        write(fds[1], &number_send, sizeof(int));
    }
    else if (child1 == 0)
    {
        close(fds[1]);
        read(fds[0], &number_received, sizeof(int));
        printf("\nChild received %d!\n", number_received);
        printf("Factorial of %d -> %lld\n", number_received, calculate_factorial(number_received));
    }
    else
    {
        perror("Fork error!\n");
        exit(1);
    }
}