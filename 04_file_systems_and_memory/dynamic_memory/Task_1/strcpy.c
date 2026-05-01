#include "strcpy.h"

char * my_strcpy(char * destination, const char *source) {
    char *start = destination;
    int i = 0;

    for (i = 0; source[i] != '\0'; i++) {
        destination[i] = source[i];
    }

    destination[i] = '\0';

    return start;
}