#ifndef FOO_H
#define FOO_H

#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>

int* create_array(int n);
int find_max(int *arr, int n);
int find_min(int *arr, int n);
void init_arr(int *arr, int n);
void print_arr(int* arr, int n);

#endif
