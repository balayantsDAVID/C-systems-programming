#include <stdio.h>
#include <string.h>
#define SIZE 50

void input_arr(char *arr);
char get_finding_char();
int count_char(char *arr, char letter);
void print_arr(char *arr, char letter, int count);

char arr[SIZE];

int main()
{
    input_arr(arr);

    char character = get_finding_char();
    int count = count_char(arr, character);
    print_arr(arr, character, count);

    return 0;
}

void input_arr(char *arr)
{
    printf("Please input a word (max 50 symbols)!\n");
    scanf("%s", arr);
}

char get_finding_char()
{
    char a = 0;

    printf("Please input a character you want to find in a word!\n");
    scanf(" %c", &a);

    return a;
}

void print_arr(char *arr, char letter, int count)
{
    printf("There are %d %cs in %s\n", count, letter, arr);
}

int count_char(char *arr, char letter)
{
    int count = 0;
    int arr_length = strlen(arr);
    for (int i = 0; i < arr_length; i++)
    {
        if (arr[i] == letter)
        {
            ++count;
        }
    }

    return count;
}
