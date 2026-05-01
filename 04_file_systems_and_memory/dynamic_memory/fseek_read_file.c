#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    FILE *file = fopen("./example.txt", "r+");
    if (file == NULL)
    {
        perror("Can't open!");
    }

    fseek(file, 10, SEEK_CUR);
    printf("My current position is %ld\n", ftell(file));

    fprintf(file, "Text: Hello World!");
}