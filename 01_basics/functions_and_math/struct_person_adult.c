#include <stdio.h>

typedef struct
{
    char name[50];
    int age;
} Person;

int main()
{
    Person obj;

    printf("Please insert a name for the Person!\n");
    scanf("%s", obj.name);

    printf("Please insert age for %s\n", obj.name);
    scanf("%d", &obj.age);

    if (obj.age < 18)
    {
        printf("%s is not adult\n", obj.name);
    }
    else
    {
        printf("%s is adult\n", obj.name);
    }
}
