#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char *name;
    int grade;
} Student;

int main()
{
    int count = 0;
    printf("Please input the count of the Students!\n");
    scanf("%d", &count);

    while (count <= 1)
    {
        printf("The count must be greater than 1!\t Please input again\n");
        scanf("%d", &count);
    }

    Student *arr = (Student *)calloc(count, sizeof(Student));

    while (getchar() != '\n' && !feof(stdin))
        ;

    for (int i = 0; i < count; i++)
    {
        char tmp[1024] = {};
        printf("Please input name for Student %d\n", i + 1);
        fgets(tmp, 1024, stdin);
        size_t length = strlen(tmp);
        if (length > 0 && tmp[length - 1] == '\n')
        {
            tmp[length - 1] = '\0';
            length--;
        }
        arr[i].name = (char *)malloc(length + 1);
        strcpy(arr[i].name, tmp);
        arr[i].grade = arc4random() % 20;
        printf("Student %d: %s, %d\n", i + 1, arr[i].name, arr[i].grade);
    }

    int great = 0;
    for (int i = 1; i < count; ++i)
    {
        if (arr[i].grade > arr[great].grade)
        {
            great = i;
        }
    }

    printf("The smartest Student is %s, his grade is %d!\n", arr[great].name, arr[great].grade);

    for (int i = 0; i < count; i++)
    {
        free(arr[i].name);
    }
    free(arr);
}
