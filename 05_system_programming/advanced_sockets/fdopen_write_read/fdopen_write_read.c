#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

int main()
{
    int fd = open("./data.txt", O_RDWR | O_TRUNC | O_CREAT, 0777);
    if (fd == -1)
    {
        perror("open error!\n");
        exit(1);
    }

    char *buffer = "Hello World!\n";
    for (int i = 0; i < 5; i++)
    {
        write(fd, buffer, strlen(buffer) - 1);
    }

    if (lseek(fd, 0, SEEK_SET) == -1)
    {
        perror("lseek error");
        close(fd);
        return 1;
    }

    FILE *file = fdopen(fd, "r");
    if (file == NULL)
    {
        perror("Fdopen error!\n");
        close(fd);
        exit(1);
    }

    char read_buffer[64];
    while (fgets(read_buffer, sizeof(read_buffer), file) != NULL)
    {
        printf("%s", read_buffer);
    }

    if (fclose(file) != 0)
    {
        perror("fclose error");
        return 1;
    }

    return 0;
}