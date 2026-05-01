#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <string.h>
#include <sys/wait.h>
#define BUFFER_SIZE 4096

int main()
{
    int fd = open("./mmap_3.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("Error open file!\n");
        exit(1);
    }

    int size_fd = lseek(fd, 0, SEEK_END);
    if (size_fd == -1)
    {
        perror("Error file size!\n");
    }

    printf("The size of the file is %d\n", size_fd);
    lseek(fd, 0, SEEK_SET);

    char *memory = (char *)mmap(NULL, size_fd, PROT_READ, MAP_PRIVATE, fd, 0);
    if (memory == -1)
    {
        perror("VM error!\n");
        close(fd);
        exit(1);
    }

    int word_count = 0;
    for (int i = 0; i < size_fd; i++)
    {
        if (memory[i] == ' ' || memory[i] == '\n' || memory[i] == '\t')
        {
            word_count++;
        }
    }

    printf("Word cont of the file is %d\n", word_count);
    munmap(memory, size_fd);

    close(fd);
}