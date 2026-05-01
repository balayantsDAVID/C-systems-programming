#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_CONN 5
#define PORT 5005

int find_operator_index(char *input);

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

    char expression[60] = {};

    if (recv(clientfd, expression, sizeof(expression), 0) == -1)
    {
        perror("recv error\n");
        close(clientfd);
        close(socketfd);
        exit(1);
    }
    else
    {
        printf("The expression is: %s\n", expression);
    }

    int oper_index = find_operator_index(expression);
    if (oper_index == -1)
    {
        perror("wrong expression\n");
        close(clientfd);
        close(socketfd);
        exit(1);
    }

    char operator = expression[oper_index];

    double num1 = atof(expression);

    char *num2_str = expression + oper_index + 1;
    while (*num2_str == ' ')
    {
        num2_str++;
    }
    double num2 = atof(num2_str);

    printf("Num 1 -> %.2f\n", num1);
    printf("Operator -> %c\n", operator);
    printf("Num 2 -> %.2f\n", num2);

    double result = 0;
    switch (operator)
    {
    case '+':
        result = num1 + num2;
        break;
    case '-':
        result = num1 - num2;
        break;
    case '*':
        result = num1 * num2;
        break;
    case '/':
        result = num1 / num2;
        break;
    }

    char response[100] = {};
    sprintf(response, "%.2f", result);

    if (send(clientfd, response, sizeof(response), 0) == -1)
    {
        perror("send error\n");
        close(clientfd);
        close(socketfd);
        exit(1);
    }
    else
    {
        printf("The result have been sent!\n");
    }

    close(clientfd);
    close(socketfd);

    return 0;
}

int find_operator_index(char *input)
{
    char operators[] = {"+-*/"};
    int input_length = strlen(input);
    int operators_length = strlen(operators);

    for (int i = 0; i < input_length; i++)
    {
        for (int j = 0; j < operators_length; j++)
        {
            if (input[i] == operators[j])
            {
                return (i);
            }
        }
    }

    return -1;
}