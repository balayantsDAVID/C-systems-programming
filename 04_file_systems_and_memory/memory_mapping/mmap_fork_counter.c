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
    int *memory = (int *)mmap(NULL, BUFFER_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANON, -1, 0);
    if (memory == -1)
    {
        perror("Memory Error!\n");
        exit(1);
    }

    pid_t child = fork();

    if (child < 0)
    {
        perror("Child Error!\n");
        munmap(memory, BUFFER_SIZE);
        exit(1);
    }
    else if (child > 0)
    {
        memory[0] = arc4random() % 100;
        wait(NULL);
        printf("The power of %d is %d\n", memory[0], memory[1]);
        munmap(memory, BUFFER_SIZE);
    }
    else if (child == 0)
    {
        sleep(1);
        memory[1] = memory[0] * memory[0];
        munmap(memory, BUFFER_SIZE);
        exit(0);
    }
}