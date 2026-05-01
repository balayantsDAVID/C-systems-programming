#include <stdio.h>

int main()
{
    int number = 0;

    printf("Please input a number for square matrix:\n");
    scanf("%d", &number);

    char arr[number];

    for (int i = 0; i < number; i++)
    {
        printf("Please input a number/letter for array\n");
        scanf(" %c", &arr[i]);
    }

    for (int i = 0; i < number; i++)
    {
        if (arr[i] == arr[number - 1 - i])
        {
            continue;
        }
        else
        {
            printf("The array is not palindrome\n");
            break;
        }
    }
}
