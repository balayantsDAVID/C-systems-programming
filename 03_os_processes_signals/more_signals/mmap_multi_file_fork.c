#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>

#define FILE_NAME 50
#define SIZE 3

int main()
{
    char file1[FILE_NAME] = {};
    char file2[FILE_NAME] = {};

    printf("Please input name for file 1!\n");
    scanf("%49[^\n]", file1);

    getchar();

    printf("Please input name for file 2!\n");
    scanf("%49[^\n]", file2);

    int fd1 = open(file1, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd1 == -1)
    {
        perror("File 1 error\n");
        exit(1);
    }
    else
    {
        printf("File 1 successfully created!\n");
    }

    int fd2 = open(file2, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd2 == -1)
    {
        perror("File 2 error\n");
        exit(1);
    }
    else
    {
        printf("File 2 successfully created!\n");
    }

    char text1[] = {"AAABBBCCCDDDEEE"};
    char text2[] = {"111222333444555"};

    if (write(fd1, text1, strlen(text1)) > 0)
    {
        printf("Info written in file 1\n");
    }
    else
    {
        perror("File 1 write\n");
        close(fd1);
        close(fd2);
        exit(1);
    }

    if (write(fd2, text2, strlen(text2)) > 0)
    {
        printf("Info written in file 2\n");
    }
    else
    {
        perror("File 2 write\n");
        close(fd1);
        close(fd2);
        exit(1);
    }

    lseek(fd1, 0, SEEK_SET);
    lseek(fd2, 0, SEEK_SET);

    char *merged_content = (char *)malloc(0);
    if (merged_content == NULL)
    {
        perror("Buffer create error\n");
        close(fd1);
        close(fd2);
        exit(1);
    }

    int fd_merged = open("./merged.txt", O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd_merged == -1)
    {
        perror("File merged error\n");
        exit(1);
    }
    else
    {
        printf("Merged file successfully created!\n");
    }

    char buffer1[SIZE];
    char buffer2[SIZE];
    ssize_t bytes_read1 = 0;
    ssize_t bytes_read2 = 0;

    int merged_size = 0;
    while (1)
    {
        bytes_read1 = read(fd1, buffer1, SIZE);
        bytes_read2 = read(fd2, buffer2, SIZE);

        if (bytes_read1 <= 0 && bytes_read2 <= 0)
        {
            break;
        }

        // 4. Ավելացնել ֆայլ 1-ի բովանդակությունը, եթե կարդացվել է
        if (bytes_read1 > 0)
        {
            char *temp = (char *)realloc(merged_content, merged_size + bytes_read1);
            if (temp == NULL)
            {
                perror("Temp error!\n");
                free(merged_content);
                close(fd1);
                close(fd2);
                close(fd_merged);
                exit(1);
            }
            else
            {
                merged_content = temp;
            }
            memcpy(merged_content + merged_size, buffer1, bytes_read1);
            merged_size += bytes_read1;
        }

        // 5. Ավելացնել ֆայլ 2-ի բովանդակությունը, եթե կարդացվել է
        if (bytes_read2 > 0)
        {
            char *temp = (char *)realloc(merged_content, merged_size + bytes_read2);
            if (temp == NULL)
            {
                perror("Temp error!\n");
                free(merged_content);
                close(fd1);
                close(fd2);
                close(fd_merged);
                exit(1);
            }
            else
            {
                merged_content = temp;
            }
            memcpy(merged_content + merged_size, buffer2, bytes_read2);
            merged_size += bytes_read2;
        }
    }

    if (write(fd_merged, merged_content, merged_size) == -1)
    {
        perror("Error writing to merged file");
    }

    free(merged_content);
    close(fd1);
    close(fd2);
    close(fd_merged);

    return 0;
}