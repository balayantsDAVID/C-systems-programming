#include "func1.h"

void print_to_file(const char *filename, const char *text){
    FILE* file = fopen(filename, "w+");

    if(file == NULL){
        perror("File open\n");
        return;
    }

    fprintf(file, "%s", text);

    fclose(file);
}