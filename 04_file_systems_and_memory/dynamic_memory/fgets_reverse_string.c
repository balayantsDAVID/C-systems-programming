#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

void get_st(char *arr);
void reverse(char *arr);

int main()
{
    char arr[1024];
    get_st(arr);

    reverse(arr);
    printf("%s\n", arr);
}

void get_st(char *arr)
{
    fgets(arr, 1024, stdin);
}

void reverse(char *arr)
{
    int length = strlen(arr);
    for (int i = 0; i < (length) / 2; i++)
    {
        int tmp = arr[i];
        arr[i] = arr[length - 1 - i];
        arr[length - 1 - i] = tmp;
    }
}