#include<stdio.h>

int main(){
    int num = 0;

    printf("Input a number to see the magic!\n");
    scanf("%d", &num);

    for (int i = 1; i <= num; i++)
    {
        for (int a = 1; a <= i; a++)
        {
            printf("*");
        }
        printf("\n");
    }
    
    return 0;
}