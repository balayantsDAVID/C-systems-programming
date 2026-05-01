#include <stdio.h>
#include <string.h>
#define SIZE 50

void input_arr(char *arr);
void reverse_arr(char *arr, char *reversed);
void print_arr(char *arr);

char arr[SIZE];
char reversed_arr[SIZE];

int main()
{
    input_arr(arr);
    printf("Length of arr is %ld\n", strlen(arr));
    reverse_arr(arr, reversed_arr);
    print_arr(reversed_arr);

    return 0;
}

void input_arr(char *arr)
{
    printf("Please input a word (max 50 symbols)!\n");
    scanf("%s", arr);
}

void print_arr(char *arr)
{
    printf("%s", arr);
}

void reverse_arr(char *arr, char *reversed)
{
    for (int i = 0; i < strlen(arr); i++)
    {
        reversed[i] = arr[strlen(arr) - 1 - i];
        reversed[strlen(arr)] = '\0';
    }
}