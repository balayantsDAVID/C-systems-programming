#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

int main()
{
    int fds[2] = {};

    if (pipe(fds) == -1)
    {
        perror("Pipe failed!\n");
        exit(1);
    }

    char text_to_child[256] = {};
    fgets(text_to_child, 256, stdin);
    int len = strlen(text_to_child);
    text_to_child[len - 1] = '\0';

    pid_t child = fork();

    if (child < 0)
    {
        perror("Fork error!\n");
        exit(1);
    }
    else if (child == 0)
    {
        close(fds[1]);

        char text_from_parent[256] = {};
        read(fds[0], text_from_parent, 256);

        printf("\nI am child, I have received <<%s>> from parent\n", text_from_parent);
        exit(0);
    }
    else if (child > 0)
    {
        close(fds[0]);

        write(fds[1], text_to_child, 256);

        printf("\nI am parent, I am sending <<%s>> to child\n", text_to_child);
        waitpid(child, NULL, 0);
    }
}