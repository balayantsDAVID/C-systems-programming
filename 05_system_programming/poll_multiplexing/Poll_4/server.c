#include <arpa/inet.h>
#include <poll.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#define MAX_CLIENTS 10
#define PORT 54000

int main()
{
    struct sockaddr_in server;
    int clinet;

    server.sin_port = htons(PORT);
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

    struct pollfd fds[1 + MAX_CLIENTS];

    fds[0].fd = sockfd;
    fds[0].events = POLLIN;

    for (int i = 1; i <= MAX_CLIENTS; i++)
    {
        fds[i].fd = -1;
        fds[i].events = POLLIN;
    }

    while (1)
    {
        poll(fds, 1 + MAX_CLIENTS, -1);

        if (fds[0].revents & POLLIN)
        {
            int client = accept(sockfd, NULL, NULL);
            printf("New client: %d\n", client - 3);

            for (int i = 1; i <= MAX_CLIENTS; i++)
            {
                if (fds[i].fd == -1)
                {
                    fds[i].fd = client;
                    break;
                }
            }
        }

        for (int i = 1; i <= MAX_CLIENTS; i++)
        {
            if (fds[i].fd == -1)
                continue;

            if (fds[i].revents & POLLIN)
            {
                char buf[256];
                int r = read(fds[i].fd, buf, sizeof(buf) - 1);

                if (r <= 0)
                {
                    printf("Client disconnected: %d\n", fds[i].fd - 3);
                    close(fds[i].fd);
                    fds[i].fd = -1;
                }
                else
                {
                    buf[r] = '\0';
                    if (strcmp(buf, "exit\n") == 0 || strcmp(buf, "Exit\n") == 0 || strcmp(buf, "Exit\n") == 0)
                    {
                        printf("Client exit: %d\n", fds[i].fd);
                        close(fds[i].fd);
                        fds[i].fd = -1;
                    }
                    else
                    {
                        printf("Client %d %s", fds[i].fd - 3, buf);
                        for (int j = 1; j <= MAX_CLIENTS; j++)
                        {
                            if (fds[j].fd != -1 && fds[j].fd != fds[i].fd)
                            {
                                send(fds[j].fd, buf, r, 0);
                            }
                        }
                    }
                }
            }
        }
    }
}
