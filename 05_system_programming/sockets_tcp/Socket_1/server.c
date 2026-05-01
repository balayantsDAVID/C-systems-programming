#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CONNECT 5
#define TEXT_SIZE 5003

int main()
{
    struct sockaddr_in server;
    struct sockaddr_in client;

    socklen_t client_size = sizeof(client);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("Socket error!\n");
        exit(1);
    }

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Bind error!\n");
        close(sockfd);
        exit(1);
    }

    if (listen(sockfd, MAX_CONNECT) == -1)
    {
        perror("Listen error!\n");
        close(sockfd);
        exit(1);
    }

    int client_fd = accept(sockfd, (struct sockaddr *)&client, &client_size);
    if (client_fd == -1)
    {
        perror("Accept error!\n");
        close(sockfd);
        exit(1);
    }

    char text_from_client[TEXT_SIZE] = {};
    if (recv(client_fd, text_from_client, sizeof(text_from_client), 0) < 0)
    {
        perror("Receive error!\n");
        close(sockfd);
        close(client_fd);
        exit(1);
    }

    printf("Text from client: %s\n", text_from_client);

    if (send(client_fd, text_from_client, sizeof(text_from_client), 0) < 0)
    {
        perror("Send error!\n");
        close(sockfd);
        close(client_fd);
        exit(1);
    }

    close(sockfd);
    close(client_fd);
}