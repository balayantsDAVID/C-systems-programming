#include <arpa/inet.h>
#include <poll.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#define max_val 10

int main()
{
    struct sockaddr_in server;
    int clinet;

    server.sin_port = htons(55624);
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket error!\n");
        exit(1);
    }

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("bind error\n");
        exit(1);
    }

    if (listen(sockfd, 10) == -1)
    {
        perror("listen error\n");
        exit(1);
    }

    struct pollfd fds[max_val + 1];

    fds[0].fd = sockfd;
    fds[0].events = POLLIN;

    for (int i = 1; i <= max_val; i++)
    {
        fds[i].fd = -1;
        fds[i].events = POLLIN;
    }

    int client_fd = -1;

    while (1)
    {
        int acc = poll(fds, max_val + 1, -1);

        if (fds[0].revents & POLLIN)
        {
            client_fd = accept(sockfd, NULL, NULL);
            if (client_fd < 0)
            {
                perror("accept\n");
            }
            else
            {
                for (int i = 1; i <= max_val + 1; i++)
                {
                    if (fds[i].fd == -1)
                    {
                        fds[i].fd = client_fd;
                        break;
                    }
                }

                printf("Connected\n");
            }
        }

        for (int i = 1; i <= 10; i++)
        {
            if (fds[i].fd != -1 && (fds[0].revents & POLLIN))
            {
                char buffer[1024] = {};
                if (recv(fds[i].fd, buffer, sizeof(buffer) - 1, 0) == -1)
                {
                    perror("recv error\n");
                }
                printf("%s\n", buffer);
            }
            else
            {
                continue;
            }
        }
    }

    close(sockfd);
    return 0;
}