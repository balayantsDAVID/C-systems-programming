#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 5005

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

    char input[60] = {};
    printf("Please input math expression!\n");
    scanf("%[^\n]", input);

    if (send(socketfd, input, sizeof(input), 0) == -1)
    {
        perror("send error\n");
        close(socketfd);
        exit(1);
    }
    else
    {
        printf("\nThe expression has been sucessfully sent!\n");
    }

    char response[100] = {};
    if (recv(socketfd, response, sizeof(response), 0) == -1)
    {
        perror("recv error\n");
        close(socketfd);
        exit(1);
    }
    else
    {
        printf("%s = %s\n", input, response);
    }

    close(socketfd);
    return 0;
}