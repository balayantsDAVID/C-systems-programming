#ifndef FOOH_H
#define FOO_H

#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>

FILE* open_file(const char* filename, const char* mode);
int my_fputs(const char* str, FILE* stream);
char* my_fgets(char* str, int n, FILE* stream);
int my_strcmp(FILE* stream1, FILE* stream2);
char* read_file_content(FILE* stream);
int close_file(FILE* stream);

#endif