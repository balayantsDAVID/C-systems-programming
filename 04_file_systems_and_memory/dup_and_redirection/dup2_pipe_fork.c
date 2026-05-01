#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>

int main()
{
    int fds[2] = {};
    if (pipe(fds) == -1)
    {
        perror("Pipe error!\n");
        exit(1);
    }

    pid_t child = fork();
    if (child < 0)
    {
        perror("Fork Error!\n");
    }
    else if (child == 0)
    {
        dup2(fds[0], 0);
        close(fds[0]);
        close(fds[1]);
        execlp("sort", "sort", NULL);
    }
    else if (child > 0)
    {
        close(fds[0]);
        write(fds[1], "banana\n", 7);
        write(fds[1], "apple\n", 6);
        write(fds[1], "pear\n", 5);
        close(fds[1]);
        wait(NULL);
    }
}