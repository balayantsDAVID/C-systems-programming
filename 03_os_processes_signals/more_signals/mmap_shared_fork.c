#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>

int main()
{
    int fd = open("./shared.txt", O_CREAT | O_TRUNC | O_RDWR);
    if (fd == -1)
    {
        perror("File open Error!\n");
        exit(1);
    }

    char text[] = {"Hello Shared Memory!"};
    write(fd, text, strlen(text));

    ftruncate(fd, 4096);

    char *memory = (char *)mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (memory == MAP_FAILED)
    {
        perror("Memory error!\n");
        munmap(memory, 4096);
        exit(1);
    }

    pid_t child = fork();
    if (child < 0)
    {
        perror("Fork Error!\n");
        exit(1);
        munmap(memory, 4096);
        close(fd);
    }
    else if (child == 0)
    {
        char child_text[] = {"Hello, I'm child, I've changed the text!"};
        strcpy(memory, child_text);
        msync(memory, 4096, MS_SYNC);
        exit(0);
    }
    else if (child > 0)
    {
        waitpid(child, NULL, 0);
        printf("I'm parent: the text is -> %s\n", memory);
    }

    munmap(memory, 4096);
    close(fd);
}