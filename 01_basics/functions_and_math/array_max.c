#include <stdio.h>
#define NUMBER 5
int main()
{
    int arr[NUMBER] = {};
    int mec = 0;

    for (int i = 1; i <= NUMBER; i++)
    {
        scanf("%d", &arr[i]);
        if (arr[i] > mec)
        {
            mec = arr[i];
        }
    }

    printf("%d/n", mec);
    return 0;
}