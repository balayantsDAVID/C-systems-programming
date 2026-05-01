#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>

#define PORT 8081
#define MAXCONN 5
#define PAGE_SIZE 4096

volatile sig_atomic_t msg_count = 0;

void handler(int signum);

int main()
{
    if (signal(SIGUSR1, handler) == SIG_ERR)
    {
        perror("Handler error!\n");
        exit(1);
    }

    struct sockaddr_in server;
    struct sockaddr_in client;

    socklen_t client_length = sizeof(client);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1)
    {
        perror("Socket error!\n");
        exit(1);
    }

    if (bind(socket_fd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Bind error!\n");
        close(socket_fd);
        exit(1);
    }

    if (listen(socket_fd, MAXCONN) == -1)
    {
        perror("Listen error!\n");
        close(socket_fd);
        exit(1);
    }

    int client_fd = accept(socket_fd, (struct sockaddr *)&client, &client_length);
    if (client_fd == -1)
    {
        perror("Accept error!\n");
        close(socket_fd);
        exit(1);
    }
    else
    {
        printf("Client connected sucessfully!\n");
    }

    printf("My PID is: %d\n", getpid());

    int file_fd = open("./log.txt", O_RDWR | O_CREAT | O_TRUNC, 0777);
    if (file_fd == -1)
    {
        perror("File open error!\n");
        close(client_fd);
        close(socket_fd);
        exit(1);
    }

    if (ftruncate(file_fd, PAGE_SIZE) == -1)
    {
        perror("Ftruncate error!\n");
        close(file_fd);
        close(client_fd);
        close(socket_fd);
        exit(1);
    }

    char *memory = (char *)mmap(NULL, PAGE_SIZE, PROT_WRITE | PROT_READ, MAP_SHARED, file_fd, 0);
    if (memory == MAP_FAILED)
    {
        perror("Mmap error!\n");
        close(file_fd);
        close(client_fd);
        close(socket_fd);
        exit(1);
    }

    int curent_offset = 0;
    ssize_t bytes_received;

    while (1)
    {
        char message[1024] = {};

        bytes_received = recv(client_fd, message, sizeof(message) - 1, 0);

        if (bytes_received > 0)
        {
            message[bytes_received] = '\0';

            if (curent_offset + bytes_received + 1 < PAGE_SIZE)
            {

                memcpy(memory + curent_offset, message, bytes_received);
                curent_offset += bytes_received;

                memory[curent_offset] = '\n';
                curent_offset++;

                ++msg_count;
            }
            else
            {
                printf("Warning: Log memory full, message skipped.\n");
            }
        }
        else if (bytes_received == 0)
        {
            printf("Client disconnected gracefully. Stopping recv loop.\n");
            break;
        }
        else
        {
            perror("Recv error!\n");
            break;
        }
    }

    if (ftruncate(file_fd, curent_offset) == -1)
    {
        perror("Final ftruncate error!\n");
    }

    printf("Messages count is: %d\n", msg_count);

    munmap(memory, PAGE_SIZE);
    close(file_fd);
    close(client_fd);
    close(socket_fd);
    return 0;
}

void handler(int signum)
{
    printf("Server received SIGUSR1, signalNUMBER:%d\n", signum);
    printf("Message count is %d\n", msg_count);
}