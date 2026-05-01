#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>
#define TEXT_SIZE 1024

int main()
{
    int fds1[2] = {};

    if (pipe(fds1) == -1)
    {
        perror("Pipe error\n");
        exit(1);
    }
    pid_t child1 = fork();
    if (child1 < 0)
    {
        perror("Child1 error\n");
        exit(1);
    }
    else if (child1 == 0)
    {
        close(fds1[0]);
        char text[TEXT_SIZE] = {};
        scanf("%[^\n]", text);
        write(fds1[1], text, TEXT_SIZE);
    }
    else if (child1 > 0)
    {

        pid_t child2 = fork();
        if (child2 < 0)
        {
            perror("Child2 error!\n");
            exit(0);
        }
        else if (child2 == 0)
        {
            close(fds1[1]);
            char text_from_child[TEXT_SIZE] = {};
            read(fds1[0], text_from_child, TEXT_SIZE);
            int length = strlen(text_from_child);

            int saved_stdout = open("./len.txt", O_CREAT | O_TRUNC | O_WRONLY);
            dup2(saved_stdout, 1);

            printf("The length is: %d\n", length);
            close(saved_stdout);
            close(fds1[0]);
            exit(0);
        }
        else if (child2 > 0)
        {
            close(fds1[0]);
            close(fds1[1]);
            waitpid(child2, NULL, 0);
        }
        waitpid(child1, NULL, 0);
    }
}