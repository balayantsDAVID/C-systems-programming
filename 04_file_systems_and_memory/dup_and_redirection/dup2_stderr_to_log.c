#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int main()
{
    int fd_err = open("./errors.log", O_WRONLY | O_TRUNC, 0644);
    dup2(fd_err, 2);

    int fd = open("./file.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("Error file open!\n");
    }
}