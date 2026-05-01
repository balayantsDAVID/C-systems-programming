#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <string.h>

int main()
{
    int fd = open("./data.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd == -1)
    {
        perror("Open file!\n");
        exit(1);
    }
    ftruncate(fd, 50);

    char *memory = (char *)mmap(NULL, 50, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    strcpy(memory, "HELLO MMAP!\n");

    munmap(memory, 50);
    close(fd);

    return 0;
}