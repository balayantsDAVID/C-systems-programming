#ifndef FOO_H
#define FOO_H

#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>

int get_size();
void init_array(int* arr, int size);
int even_count (int* arr, int size);
void init_new_array(int* arr, int* arr_new, int size, int size_new);
void print_array(int* arr, int size);

#endif
