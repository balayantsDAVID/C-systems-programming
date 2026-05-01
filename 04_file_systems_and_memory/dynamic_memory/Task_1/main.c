#include "strcpy.h"

int main(){
    const char buf[50] = {"Hello World! My name is David!"};

    char text[50] = {};

    my_strcpy(text, buf);
    printf("New string is: %s\n", text);
}