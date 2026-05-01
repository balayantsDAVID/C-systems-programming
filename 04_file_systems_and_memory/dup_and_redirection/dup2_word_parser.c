#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_WORDS 10
#define MAX_WORD_LENGTH 50

int find_index(char *text, char character, int index_start);
void text_with_index(int index_start, int index_end, char *text_input, char *text_output);
char *find_filename(char *text);
char **initialize_memory(int num_words, int max_length);
void cleanup_memory(char **memory, int num_words);
int parse_command(char *text_input, char **memory_output);

int main()
{
    char **memory = initialize_memory(MAX_WORDS, MAX_WORD_LENGTH);
    if (memory == NULL)
    {
        return 1;
    }

    printf("Please input a command (exmp <pwd > data.txt>), don't forget about spaces!\n");
    char text_from_user[1024] = {};
    scanf("%[^\n]", text_from_user);

    int word_count = parse_command(text_from_user, memory);

    char *filename = find_filename(text_from_user);

    if (word_count < MAX_WORDS)
    {
        memory[word_count] = NULL;
    }

    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1)
    {
        perror("File open error\n");
        cleanup_memory(memory, MAX_WORDS);
        free(filename);
        exit(1);
    }

    pid_t child = fork();
    if (child < 0)
    {
        perror("Fork Error!\n");
        cleanup_memory(memory, MAX_WORDS);
        free(filename);
        exit(1);
    }
    else if (child > 0)
    {
        waitpid(child, NULL, 0);
        cleanup_memory(memory, MAX_WORDS);
        free(filename);
        exit(0);
    }
    else if (child == 0)
    {
        dup2(fd, 1);
        if (execvp(memory[0], memory) == -1)
        {
            perror("Command execution failed\n");
            cleanup_memory(memory, MAX_WORDS);
            free(filename);
            exit(1);
        }
        cleanup_memory(memory, MAX_WORDS);
        free(filename);
        exit(0);
    }
}

int find_index(char *text, char character, int index_start)
{
    int inner_index = index_start + 1;

    while (text[inner_index] != '\0')
    {
        if (text[inner_index] == character)
        {
            return inner_index;
        }

        inner_index++;
    }

    return -1;
}

void text_with_index(int index_start, int index_end, char *text_input, char *text_output)
{
    int index = 0;
    for (int i = index_start; i <= index_end; i++)
    {
        text_output[index] = text_input[i];
        index++;
    }
    text_output[index] = '\0';
}

char *find_filename(char *text)
{
    int index_of_redirect = find_index(text, '>', 0);

    if (index_of_redirect == -1)
    {
        return NULL;
    }

    char *filename = (char *)malloc(50 * sizeof(char));
    if (filename == NULL)
    {
        perror("filename malloc failed\n");
        return NULL;
    }

    int filename_start_index = index_of_redirect + 1;
    int end_index = strlen(text) - 1;

    while (text[filename_start_index] == ' ')
    {
        filename_start_index++;
    }

    text_with_index(filename_start_index, end_index, text, filename);

    return filename;
}

char **initialize_memory(int num_words, int max_length)
{
    char **memory = (char **)malloc(num_words * sizeof(char *));
    if (memory == NULL)
    {
        perror("Failed to allocate array of pointers");
        return NULL;
    }

    for (int i = 0; i < num_words; i++)
    {
        memory[i] = (char *)malloc(max_length * sizeof(char));
        if (memory[i] == NULL)
        {
            perror("Failed to allocate memory for a word");
            for (int j = 0; j < i; j++)
            {
                free(memory[j]);
            }
            free(memory);
            return NULL;
        }
    }
    return memory;
}

void cleanup_memory(char **memory, int num_words)
{
    if (memory == NULL)
    {
        return;
    }

    for (int i = 0; i < num_words; i++)
    {
        if (memory[i] != NULL)
        {
            free(memory[i]);
        }
    }

    free(memory);
}

int parse_command(char *text_input, char **memory_output)
{
    int word_start_index = 0;
    int word_count = 0;
    int space_index;

    int string_length = strlen(text_input);
    for (int i = 0; i < string_length; i++)
    {
        if (text_input[i] == ' ' || text_input[i] == '>')
        {

            int word_end_index = i - 1;
            if (word_start_index <= word_end_index)
            {
                if (word_count < MAX_WORDS)
                {
                    text_with_index(word_start_index, word_end_index, text_input, memory_output[word_count]);
                    word_count++;
                }
            }

            word_start_index = i;
            while (text_input[word_start_index] == ' ' || text_input[word_start_index] == '>')
            {
                word_start_index++;
            }

            i = word_start_index - 1;
        }
    }

    return word_count;
}