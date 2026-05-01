#include <stdio.h>
#include <stdlib.h>

int check_degree_of_2(int number);

int main()
{
    int num = arc4random() % 10;
    int degree_flag = 0;

    degree_flag = check_degree_of_2(num);
    if (degree_flag == 0)
    {
        printf("Number %d is degree of 2!\n", num);
    }
    else if (degree_flag == 1)
    {
        printf("Number %d is not degree of 2!\n", num);
    }

    return 0;
}

int check_degree_of_2(int number)
{
    int flag = 0;
    if (number == 0)
    {
        flag = 1;
    }
    else if ((number & (number - 1)) == 0)
    {
        flag = 0;
    }
    else
    {
        flag = 1;
    }

    return flag;
}