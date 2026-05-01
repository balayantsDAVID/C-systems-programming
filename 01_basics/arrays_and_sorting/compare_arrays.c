#include <stdio.h>

int main()
{
    int number = 0;
    printf("Please input the quantity of numbers!\n");
    scanf("%d", &number);

    int arr1[number];
    int arr2[number];

    for (int i = 0; i < number; i++)
    {
        printf("Please input an interger for the first array number %d:\n", i + 1);
        scanf("%d", &arr1[i]);
    }

    for (int i = 0; i < number; i++)
    {
        printf("Please input an interger for the second array number %d:\n", i + 1);
        scanf("%d", &arr2[i]);
    }

    for (int i = 0; i < number; i++)
    {
        if (arr1[i] != arr2[i])
        {
            return 1;
        }
    }

    printf("Arrays are equal!");

    return 0;
}