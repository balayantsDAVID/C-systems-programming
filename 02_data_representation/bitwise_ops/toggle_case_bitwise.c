#include <stdio.h>

int upper_lower_case(char letter);

int main()
{
    char c = 0;
    char new_c = 0;

    do
    {
        printf("Please input one lowercase or uppercase letter!\n");
        scanf(" %c", &c);
    } while (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')));

    new_c = upper_lower_case(c);
    printf("%c -> %c\n", c, new_c);

    return 0;
}

int upper_lower_case(char letter)
{
    letter = (letter ^ 32);
    return letter;
}