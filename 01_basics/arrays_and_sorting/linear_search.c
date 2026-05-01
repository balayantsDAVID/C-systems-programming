#include <stdio.h>

int main()
{

    int arr[10] = {};

    int target = -1;
    int target_index;
    printf("Please input the target!\n");
    scanf("%d", &target);

    for (int i = 0; i < 10; i++)
    {
        printf("Input number %d for array!\n", i + 1);
        scanf("%d", &arr[i]);
    }

    for (int i = 0; i < 10; i++)
    {
        if (arr[i] == target)
        {
            target_index = i + 1;
            break;
        }
    }

    printf("The target's index is: %d\n", target_index);

    return 0;
}