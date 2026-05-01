#include<stdio.h>
#define NUMBER 5
int main(){
    int arr[NUMBER] = {};
    int poqr;

    for (int i = 1; i <= NUMBER; i++)
    {
        scanf("%d", &arr[i]);
        if (arr[i] < poqr)
        {
            poqr = arr[i];
        }
        
    }

    printf("%d/n", poqr);
    return 0;
}