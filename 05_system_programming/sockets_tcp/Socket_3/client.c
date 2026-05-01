#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8888
#define MAX_BUFFER_SIZE 256

int main()
{
    char *ip = "127.0.0.1";

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (inet_pton(AF_INET, ip, &server.sin_addr.s_addr) == -1)
    {
        perror("inet_pton error\n");
        exit(1);
    }

    int socketfd = socket(AF_INET, SOCK_STREAM, 0);
    if (socketfd == -1)
    {
        perror("socket error\n");
        exit(1);
    }

    if (connect(socketfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("connect error\n");
        close(socketfd);
        exit(1);
    }

    char input_message[MAX_BUFFER_SIZE] = {};

    printf("Input expression (example encodedtext:3): \n");
    fgets(input_message, MAX_BUFFER_SIZE, stdin);
    input_message[strcspn(input_message, "\n")] = 0;

    if (send(socketfd, input_message, strlen(input_message), 0) == -1)
    {
        perror("send error");
        close(socketfd);
        exit(1);
    }
    printf("sucessfully sent: %s\n", input_message);

    char server_response[50] = {0};
    ssize_t bytes_received;

    bytes_received = recv(socketfd, server_response, sizeof(server_response) - 1, 0);

    if (bytes_received == -1)
    {
        perror("recv error");
    }
    else if (bytes_received == 0)
    {
        printf("Server error:\n");
    }
    else
    {
        printf("Server answer: %s\n", server_response);
    }

    close(socketfd);
    return 0;
}