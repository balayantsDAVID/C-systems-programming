#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int main()
{
    int fd_read = open("./input.txt", O_RDONLY);
    int fd_write = open("./output.txt", O_WRONLY | O_TRUNC | O_CREAT, 0644);

    if (fd_read == -1 || fd_write == -1)
    {
        perror("File open error!\n");
        exit(1);
    }

    char text_from_input[1024] = {};
    int stdout_backup = dup(1);
    dup2(fd_write, 1);
    read(fd_read, text_from_input, 1024);

    printf("%s", text_from_input);
    fflush(stdout);

    dup2(stdout_backup, 1);

    printf("<<%s>> has successfuly been written in output.txt\n", text_from_input);

    close(fd_read);
    close(fd_write);
    close(stdout_backup);
}