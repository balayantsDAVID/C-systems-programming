#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>

#define PORT 8081
#define MAXCONN 5

int find_space(char *text, int start_index);

int main()
{
    struct sockaddr_in server;
    struct sockaddr_in client;

    socklen_t client_length = sizeof(client);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1)
    {
        perror("Socket error!\n");
        exit(1);
    }

    if (bind(socket_fd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Bind error!\n");
        close(socket_fd);
        exit(1);
    }

    if (listen(socket_fd, MAXCONN) == -1)
    {
        perror("Listen error!\n");
        close(socket_fd);
        exit(1);
    }

    int client_fd = accept(socket_fd, (struct sockaddr *)&client, &client_length);
    if (client_fd == -1)
    {
        perror("Accept error!\n");
        close(socket_fd);
        exit(1);
    }
    else
    {
        printf("Client connected sucessfully!\n");
    }

    char message[1024] = {};
    if (recv(client_fd, message, sizeof(message), 0) == -1)
    {
        perror("Recv error!\n");
        close(client_fd);
        close(socket_fd);
        exit(1);
    }

    printf("\n%s\n", message);

    int index = 0;
    char *cursor = message;
    int result = 0;

    while (*cursor != '\0')
    {
        int num = 0;

        int start_offset = cursor - message;
        index = find_space(message, start_offset);

        if (index == 0)
        {
            num = atoi(cursor);
            result += num;
            break;
        }

        message[index] = '\0';

        num = atoi(cursor);
        result += num;

        cursor = message + index + 1;

        if (*cursor == '+')
        {
            cursor += 2;
        }
        else
        {
            if (*cursor != '\0' && (*cursor < '0' || *cursor > '9'))
            {
                break;
            }
        }
    }

    printf("Result: %d\n", result);

    close(client_fd);
    close(socket_fd);
}

int find_space(char *text, int start_index)
{
    char *space_ptr = strchr(text + start_index, ' ');

    if (space_ptr == NULL)
    {
        return 0;
    }

    return space_ptr - text;
}