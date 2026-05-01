#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#define SIZE 5

struct Employee
{
    char name[50];
    unsigned int salaries[6];
    int average;
};

void init_employee(struct Employee *office, int size);

int get_biggest_average(struct Employee *office, int size);

void print_employee(struct Employee obj);

int main()
{
    struct Employee arr[SIZE] = {};
    int size_arr = SIZE;
    int max_average_index = 0;

    init_employee(arr, size_arr);
    max_average_index = get_biggest_average(arr, size_arr);

    print_employee(arr[max_average_index]);
    return 0;
}

void init_employee(struct Employee *office, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("Please input name for Employee %d!\n", i + 1);
        scanf("%s", office[i].name);
        for (int j = 0; j < 6; j++)
        {
            printf("Please input salaries %d for %s!\n", j + 1, office[i].name);
            scanf("%d", &office[i].salaries[j]);
        }
    }
}

int get_biggest_average(struct Employee *office, int size)
{
    for (int i = 0; i < size; i++)
    {
        int employee_average = 0;
        for (int j = 0; j < 6; j++)
        {
            employee_average += office[i].salaries[j];
        }
        office[i].average = employee_average / 6;
    }

    int max_average = 0;
    for (int i = 1; i < size; i++)
    {
        if (office[max_average].average < office[i].average)
        {
            max_average = i;
        }
    }

    return max_average;
}

void print_employee(struct Employee obj)
{
    printf("The employees name with max average is %s", obj.name);

    printf("The employees salaries are: ");
    for (int i = 0; i < 6; i++)
    {
        printf("%d ", obj.salaries[i]);
    }
    printf("\n");

    printf("The employees average is %d", obj.average);
}