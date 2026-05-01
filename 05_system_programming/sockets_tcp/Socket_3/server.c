#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_CONN 5
#define PORT 8888
#define MAX_BUFFER_SIZE 256

int find_delimeter_index(char *input);

int main()
{
    struct sockaddr_in server;
    struct sockaddr_in client;

    socklen_t client_length = sizeof(client);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    int socketfd = socket(AF_INET, SOCK_STREAM, 0);
    if (socketfd == -1)
    {
        perror("socket error!\n");
        exit(1);
    }

    if (bind(socketfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("bind error\n");
        close(socketfd);
        exit(1);
    }

    if (listen(socketfd, MAX_CONN) == -1)
    {
        perror("listen error!\n");
        close(socketfd);
        exit(1);
    }

    int clientfd = accept(socketfd, (struct sockaddr *)&client, &client_length);
    if (clientfd == -1)
    {
        perror("accept error\n");
        close(socketfd);
        exit(1);
    }

    char input[MAX_BUFFER_SIZE] = {};
    if (recv(clientfd, input, sizeof(input), 0) == -1)
    {
        perror("recv error!\n");
        close(socketfd);
        close(clientfd);
        exit(1);
    }
    else
    {
        printf("Text received!\n");
    }

    int delimiter_index = find_delimeter_index(input);
    if (delimiter_index == -1)
    {
        send(clientfd, "Error: Delimiter not found", strlen("Error: Delimiter not found"), 0);
        close(clientfd);
        close(socketfd);
        exit(1);
    }

    char *n_str = input + delimiter_index + 1;
    int n = atoi(n_str);

    if (n <= 0)
    {
        send(clientfd, "Error: N must be positive", strlen("Error: N must be positive"), 0);
        close(clientfd);
        close(socketfd);
        exit(1);
    }

    input[delimiter_index] = '\0';

    char decoded_text[MAX_BUFFER_SIZE] = {};
    int text_length = strlen(input);
    int j = 0;

    for (int i = 0; i < text_length; i += n)
    {
        decoded_text[j] = input[i] - n;
        j++;
    }

    decoded_text[j] = '\0';

    printf("Decoded text: %s\n", decoded_text);

    const char *response = "Decoded OK";
    if (send(clientfd, response, strlen(response), 0) == -1)
    {
        perror("send response error");
        close(clientfd);
        close(socketfd);
        exit(1);
    }

    close(socketfd);
    close(clientfd);
    return 0;
}

int find_delimeter_index(char *input)
{
    char delimeter = ':';
    int input_length = strlen(input);

    for (int i = 0; i < input_length; i++)
    {
        if (input[i] == delimeter)
        {
            return (i);
        }
    }

    return -1;
}