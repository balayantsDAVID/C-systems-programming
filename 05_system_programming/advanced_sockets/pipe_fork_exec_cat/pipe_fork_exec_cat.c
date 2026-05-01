#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

int main()
{
    int fds[2] = {};

    if (pipe(fds) == -1)
    {
        perror("pipe error!\n");
        exit(1);
    }

    pid_t child = fork();
    if (child < 0)
    {
        perror("fork error!\n");
        close(fds[1]);
        close(fds[0]);
        exit(1);
    }
    else if (child == 0)
    {
        close(fds[0]);

        dup2(fds[1], 1);

        if (execlp("cat", "cat", "input.txt", NULL) == -1)
        {
            perror("exec error!\n");
            close(fds[0]);
            exit(1);
        }

        return (0);
    }
    else if (child > 0)
    {
        close(fds[1]);
        char buffer[1024] = {};

        int file1_fd = open("./copy.txt", O_WRONLY | O_TRUNC | O_CREAT, 0777);
        if (file1_fd == -1)
        {
            perror("file error!\n");
            close(fds[0]);
        }

        while (read(fds[0], buffer, sizeof(buffer)) > 0)
        {
            write(file1_fd, buffer, strlen(buffer));
        }

        waitpid(child, NULL, 0);

        return 0;
    }
}