#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int index = 1;

    FILE *file_rd = fopen("./example.txt", "r");

    if (file_rd == NULL)
    {
        printf("Can't open file!\n");
        exit(1);
    }

    FILE *file_wr = fopen("./read.txt", "w+");

    fseek(file_rd, 1, SEEK_CUR);

    while (fgetc(file_rd) != EOF)
    {
        fputc(fgetc(file_rd), file_wr);
        fseek(file_rd, index, SEEK_CUR);
    }

    fclose(file_rd);
    fclose(file_wr);
}