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

    char *memory = (char *)mmap(NULL, BUFFER_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANON, -1, 0);
    if (memory == -1)
    {
        perror("VM error!\n");
        exit(1);
    }

    pid_t child = fork();
    if (child < 0)
    {
        perror("Fork Error!\n");
        exit(1);
    }
    else if (child == 0)
    {
        sleep(1);
        printf("Child received: %s", memory);
        munmap(memory, BUFFER_SIZE);
        exit(0);
    }
    else if (child > 0)
    {
        strcpy(memory, "Hello from PARENT process!\n");
        wait(NULL);
        munmap(memory, BUFFER_SIZE);
        exit(0);
    }

    return 0;
}