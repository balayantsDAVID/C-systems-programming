#include <stdio.h>
#include <string.h>
#define SIZE 50

void input_arr(char *arr);
int count_vowel(char *arr);
void print_arr(char *arr, int count);

char arr[SIZE];

int main()
{
    input_arr(arr);

    int count = count_vowel(arr);
    print_arr(arr, count);

    return 0;
}

void input_arr(char *arr)
{
    printf("Please input a word (max 50 symbols)!\n");
    scanf("%s", arr);
}

int count_vowel(char *arr)
{
    int count = 0;

    char vowels[] = "aeiouyAEIOUY";
    for (int i = 0; arr[i] != '\0'; i++)
    {
        for (int j = 0; vowels[j] != '\0'; j++)
        {
            if (arr[i] == vowels[j])
            {
                ++count;
                break;
            }
        }
    }

    return count;
}

void print_arr(char *arr, int count)
{
    printf("There are %d vowels in %s\n", count, arr);
}