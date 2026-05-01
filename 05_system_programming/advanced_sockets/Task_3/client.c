#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 5003
#define CONN_SIZE 5
#define TEXT_SIZE 1024

int main()
{
    char *ip = "127.0.0.1";

    const char *text = {"Hello from CLIENT!"};
    int size = strlen(text);

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (inet_pton(AF_INET, ip, &server.sin_addr.s_addr) == -1)
    {
        perror("PTON error!\n");
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("Socket Error!\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Connect error!\n");
        close(sockfd);
    }

    if ((send(sockfd, &size, sizeof(size), 0), 0) < 0)
    {
        perror("Send error size!\n");
    }

    if (send(sockfd, text, size, 0) < 0)
    {
        perror("Send error text!\n");
    }

    close(sockfd);
}