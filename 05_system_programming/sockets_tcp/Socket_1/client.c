#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define TEXT_SIZE 5003
int main()
{
    char *ip = "127.0.0.1";

    struct sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (inet_pton(AF_INET, ip, &server.sin_addr.s_addr) == -1)
    {
        perror("Pton error!\n");
        exit(1);
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("Socket error!\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Connect error!\n");
        close(sockfd);
    }

    printf("Sucessfully connected!\n");

    char text[TEXT_SIZE] = {};
    printf("Please input a text to sent to the server:\n");

    if (fgets(text, sizeof(text), stdin) == NULL)
    {
        perror("Input read error!\n");
        close(sockfd);
        exit(1);
    }

    text[strcspn(text, "\n")] = 0;

    if (send(sockfd, text, strlen(text) + 1, 0) < 0)
    {
        perror("Send error!\n");
        close(sockfd);
        exit(1);
    }

    char server_text[TEXT_SIZE] = {};
    if (recv(sockfd, server_text, sizeof(server_text), 0) < 0)
    {
        perror("Receive error!\n");
        close(sockfd);
        exit(1);
    }

    printf("Text from server\t %s\n", server_text);

    close(sockfd);
    exit(0);
}