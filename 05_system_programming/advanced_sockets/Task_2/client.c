#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8081
#define NUM_MESSAGES 5

int main()
{
    char *ip = "127.0.0.1";

    struct sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    if (inet_pton(AF_INET, ip, &server.sin_addr.s_addr) == -1)
    {
        perror("Inet_pton error!\n");
        exit(1);
    }

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1)
    {
        perror("Socket error!\n");
        exit(1);
    }

    if (connect(socket_fd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Connect error!\n");
        close(socket_fd);
        exit(1);
    }
    else
    {
        printf("Connect done!\n");
    }

    char *expression = "5 + 6 + 1 + 2 + 35 + 4 + 9";

    if (send(socket_fd, expression, strlen(expression), 0) == -1)
    {
        perror("Send error!\n");
        close(socket_fd);
        exit(1);
    }

    close(socket_fd);
    return 0;
}