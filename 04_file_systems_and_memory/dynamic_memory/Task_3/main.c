#include "foo.h"

int main(){
    const char file1_name[] = {"./file1.txt"};
    const char file2_name[] = {"./file2.txt"};
    const char file3_name[] = {"./file3.txt"};

    const char write[] = {"w"};
    const char read[] = {"r"};

    FILE* file1_w = open_file(file1_name, write);
    my_fputs("Hello, this is content for file 1.\n", file1_w);
    my_fputs("This is the second line.", file1_w);
    close_file(file1_w);

    FILE* file2_w = open_file(file2_name, write);
    my_fputs("Hello, this is content for file 1.\n", file2_w);
    my_fputs("This is the second line.", file2_w);
    close_file(file2_w);

    FILE* file3_w = open_file(file3_name, write);
    my_fputs("This content is completely different.\n", file3_w);
    my_fputs("It has a different length too.", file3_w);
    close_file(file3_w);

    printf("Files are created\n");
  
    int comparison_result;
      
    printf("\nComparison 1: '%s' vs '%s'\n", file1_name, file2_name);
    
    FILE* file1_r = open_file(file1_name, read);
    FILE* file2_r = open_file(file2_name, read);

    if (file1_r && file2_r) {
        comparison_result = my_strcmp(file1_r, file2_r);
        
        printf("Result (1=SAME, 0=DIFFERENT): %d\n", comparison_result);
        if (comparison_result == 1) {
            printf("FILES HAVE SAME TEXT\n");
        } else {
            printf("FILES HAVE DIFFERENT TEXT\n");
        }

        close_file(file1_r);
        close_file(file2_r);
    } else {
        printf("Error!\n");
    }

    
    printf("\nComparison 2: '%s' vs '%s'\n", file1_name, file3_name);

    file1_r = open_file(file1_name, read);
    FILE* file3_r = open_file(file3_name, read);

    if (file1_r && file3_r) {
        comparison_result = my_strcmp(file1_r, file3_r);
        
        printf("Result (1=SAME, 0=DIFFERENT): %d\n", comparison_result);
        if (comparison_result == 1) {
            printf("FILES HAVE SAME TEXT\n");
        } else {
            printf("FILES HAVE DIFFERENT TEXT\n");
        }
        
        close_file(file1_r);
        close_file(file3_r);
    } else {
        printf("Error!\n");
    }

    printf("\nEnd of programm\n");

    return 0;
}