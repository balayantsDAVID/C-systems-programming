#include<stdio.h>

int main(){
    int number = 0;
    printf("Please insert the quantity of numbers: \n");
    scanf("%d", &number);

    int arr[number];

    printf("Please input the numbers for array:\n");
    for (int i = 0; i < number; i++)
    {
        scanf("%d", &arr[i]);
    }

    for (int i = 0; i < number; i++)
    {
        arr[i] /= number;
        printf("The new changed number is: %d\n", arr[i]);
    }
    

    return 0;
}