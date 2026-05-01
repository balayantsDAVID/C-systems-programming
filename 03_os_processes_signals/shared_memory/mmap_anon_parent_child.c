#include <stdio.h>s
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int size = getpagesize();
    char *map = (char *)mmap(NULL, size, PROT_NONE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    pid_t pid = fork();

    if (pid > 0)
    {
        mprotect(map, size, PROT_WRITE);
        printf("Write text: \n");
        scanf("%s", map);
        wait(NULL);
        munmap(map, size);
    }
    else if (pid == 0)
    {
        mprotect(map, size, PROT_READ);
        printf("%s", map);
        munmap(map, size);
    }
}