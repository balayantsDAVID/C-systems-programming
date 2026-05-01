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
    server.sin_port = htons(54000);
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

    while (1)
    {
        char msg[256];
        int length = 0;
        printf("Enter message: ");

        fgets(msg, sizeof(msg), stdin);

        if (send(sockfd, msg, strlen(msg), 0) < 0)
        {
            perror("send failed");
        }
        else
        {
            printf("Message sent: %s", msg);
        }

        if (recv(sockfd, &length, sizeof(length), 0) < 0)
        {
            perror("recv failed");
        }
        else
        {
            printf("Message length: %d\n", length - 1);
        }
    }
}