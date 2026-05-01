#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 5003
#define CONN_SIZE 5

int main()
{
    struct sockaddr_in server;
    struct sockaddr_in client;

    socklen_t length_client = sizeof(client);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("Socket Error!\n");
        exit(1);
    }

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Bind error!\n");
        close(sockfd);
        exit(1);
    }

    if (listen(sockfd, CONN_SIZE) == -1)
    {
        perror("Listen error!\n");
        close(sockfd);
        exit(1);
    }

    int client_fd = accept(sockfd, (struct sockaddr *)&client, &length_client);
    if (client_fd == -1)
    {
        perror("Accept error!\n");
        close(sockfd);
        exit(1);
    }

    int text_size;

    if (recv(client_fd, &text_size, sizeof(int), 0) < 0)
    {
        perror("RECV size error!\n");
        close(client_fd);
        close(sockfd);
        exit(1);
    }

    char *buffer = (char *)malloc((text_size + 1) * sizeof(char));
    if (buffer == NULL)
    {
        perror("Memory error!\n");
        close(client_fd);
        close(sockfd);
        exit(1);
    }

    if (recv(client_fd, buffer, text_size, 0) < 0)
    {
        perror("RECV text error!\n");
        close(sockfd);
        exit(0);
    }

    printf("%s\n", buffer);

    free(buffer);
    close(sockfd);
    close(client_fd);
}