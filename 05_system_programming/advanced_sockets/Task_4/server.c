#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>

#define PORT 5003
#define CONN_SIZE 5
#define BUFFER_SIZE 1024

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

    FILE *file_fd = fopen("./input.txt", "r+");
    if (file_fd == NULL)
    {
        perror("File open error!\n");
        close(client_fd);
        close(sockfd);
        exit(1);
    }

    if (fseek(file_fd, 0, SEEK_END) != 0)
    {
        perror("fseek SEEK_END error!\n");
        close(client_fd);
        close(sockfd);
        exit(1);
    }

    long size_of_file = ftell(file_fd);

    if (fseek(file_fd, 0, SEEK_SET) != 0)
    {
        perror("fseek SEEK_SET error!\n");
        close(client_fd);
        close(sockfd);
        exit(1);
    }

    if (send(client_fd, &size_of_file, sizeof(int), 0) < 0)
    {
        perror("Send error size!\n");
        fclose(file_fd);
        close(sockfd);
        close(client_fd);
    }
    else
    {
        printf("Size successfully sent!\n");
    }

    char tmp_buf[BUFFER_SIZE] = {};
    while (fgets(tmp_buf, BUFFER_SIZE, file_fd) != NULL)
    {
        send(client_fd, tmp_buf, strlen(tmp_buf), 0);
    }

    printf("\nText sent!\n");
    fclose(file_fd);
    close(sockfd);
    close(client_fd);
}