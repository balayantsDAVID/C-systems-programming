#include <arpa/inet.h>
#include <poll.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    struct sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(55624);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr.s_addr);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket error\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Connect error\n");
        close(sockfd);
        exit(1);
    }

    char buff[1024] = {};
    fgets(buff, sizeof(buff), stdin);
    if (send(sockfd, buff, strlen(buff) - 1, 0) == -1)
    {
        perror("send error\n");
        exit(1);
    }

    close(sockfd);
}