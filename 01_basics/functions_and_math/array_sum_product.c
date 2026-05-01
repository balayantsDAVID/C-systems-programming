#include <stdio.h>
#define NUMBER 5
int main()
{
    int arr[NUMBER] = {};
    int gumarum = 0;
    int artadryal = 1;

    for (int i = 1; i <= NUMBER; i++)
    {
        scanf("%d", &arr[i]);
        gumarum += arr[i];
        artadryal *= arr[i];
    }

    printf("%d %d/n", artadryal, gumarum);
    return 0;
}