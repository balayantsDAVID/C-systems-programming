#include "foo.h"

FILE* open_file(const char* filename, const char* mode){
    FILE* file = fopen(filename, mode);
    if(file == NULL){
        perror("Error open\n");
        return NULL;
    }

    return file;
}

int close_file(FILE* stream){
    if (stream == NULL) {
        return 0;
    }
    int close_result = fclose(stream);
    if(close_result != 0){
        perror("Close error!");
    }
    return close_result;
}

int my_fputs(const char* str, FILE* stream){
    if (fputs(str, stream) == EOF) {
        perror("Error writing\n");
        return -1;
    }
    return 0;
}

char* my_fgets(char* str, int n, FILE* stream){
    return fgets(str, n, stream);
}

int my_strcmp(FILE* stream1, FILE* stream2){
    int char1, char2;

    fseek(stream1, 0, SEEK_SET); 
    fseek(stream2, 0, SEEK_SET); 

    do {
        char1 = fgetc(stream1);
        char2 = fgetc(stream2);

        if (char1 != char2) {
            return 0;
        }

    } while (char1 != EOF && char2 != EOF);

    if (char1 == EOF && char2 == EOF) {
        return 1;
    } else {
        return 0;
    }
}