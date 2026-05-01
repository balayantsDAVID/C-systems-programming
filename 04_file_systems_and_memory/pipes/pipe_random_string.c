#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <time.h>
#include <string.h>

void generateRandomString(char *str, int length)
{
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int i;
    if (length > 0)
    {
        srand(time(NULL));
        for (i = 0; i < length; i++)
        {
            int index = rand() % (sizeof(charset) - 1);
            str[i] = charset[index];
        }
        str[length] = '\0';
    }
    else
    {
        str[0] = '\0';
    }
}

void reverseString(char *str)
{
    char tmp;
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++)
    {
        tmp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = tmp;
    }
}

int main()
{
    int fds[2] = {};
    char random_char[11] = {};
    char buffer[20] = {};
    generateRandomString(random_char, 10);

    if (pipe(fds) == -1)
    {
        perror("Pipe failed!\n");
        exit(1);
    }

    pid_t child = fork();

    if (child < 0)
    {
        perror("Fork error!\n");
        exit(1);
    }
    else if (child == 0)
    {
        close(fds[1]);
        read(fds[0], buffer, 20);
        printf("\nChild have received: %s\n", buffer);
        reverseString(buffer);
        printf("\nReversed string is %s\n", buffer);
    }
    else if (child > 0)
    {
        close(fds[0]);
        write(fds[1], random_char, 11);
        printf("\nParent have sent: %s\n", random_char);
    }

    return 0;
}