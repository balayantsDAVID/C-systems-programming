#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#define SIZE 5

void init_matrice(int arr[][SIZE], int quantity);
void change_matrice(int arr[][SIZE], int quantity);
void print_matrice(int arr[][SIZE], int quantity);

int main()
{
    int arr[SIZE][SIZE];
    printf("Original\n");
    init_matrice(arr, SIZE);
    print_matrice(arr, SIZE);
    change_matrice(arr, SIZE);
    printf("New\n");
    print_matrice(arr, SIZE);

    return 0;
}

void init_matrice(int arr[][SIZE], int quantity)
{
    for (int i = 0; i < quantity; i++)
    {
        for (int j = 0; j < quantity; j++)
        {
            arr[i][j] = arc4random() % 20;
        }
    }
}

void change_matrice(int arr[][SIZE], int quantity)
{
    for (int i = 0; i < quantity; i++)
    {
        for (int j = 0; j < quantity; j++)
        {
            if ((i + j) % 2 == 0)
            {
                arr[i][j] = 0;
            }
        }
    }
}

void print_matrice(int arr[][SIZE], int quantity)
{
    for (int i = 0; i < quantity; i++)
    {
        for (int j = 0; j < quantity; j++)
        {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}