#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <time.h>

typedef struct
{
    int a;
    int b;
    char operator;
} Math;

char getRandomOperator()
{
    char operators[] = {'+', '-', '*', '/'};
    int numOperators = sizeof(operators) / sizeof(operators[0]);
    int randomIndex = rand() % numOperators;
    return operators[randomIndex];
}

int main()
{
    srand(time(NULL));

    int p_to_c_fds[2] = {};
    int c_to_p_fds[2] = {};

    if (pipe(p_to_c_fds) == -1 || pipe(c_to_p_fds) == -1)
    {
        perror("Pipe Error!\n");
        exit(1);
    }

    pid_t child = fork();
    if (child < 0)
    {
        perror("Fork Error!\n");
        exit(1);
    }
    else if (child > 0)
    {
        Math parent;
        close(p_to_c_fds[0]);
        close(c_to_p_fds[1]);

        parent.a = rand() % 100;
        parent.b = rand() % 100;
        parent.operator = getRandomOperator();

        write(p_to_c_fds[1], &parent, sizeof(parent));
        printf("\nParent have sent: %d %c %d\n", parent.a, parent.operator, parent.b);

        int result_parent = 0;
        read(c_to_p_fds[0], &result_parent, sizeof(int));
        printf("Parent received result: %d\n", result_parent);

        waitpid(child, NULL, 0);
    }
    else if (child == 0)
    {
        close(p_to_c_fds[1]);
        close(c_to_p_fds[0]);

        Math child;

        read(p_to_c_fds[0], &child, sizeof(child));
        printf("\nChild have received: %d %c %d\n", child.a, child.operator, child.b);

        int result_child = 0;

        switch (child.operator)
        {
        case '+':
            result_child = child.a + child.b;
            break;
        case '-':
            result_child = child.a - child.b;
            break;
        case '*':
            result_child = child.a * child.b;
            break;
        case '/':
            result_child = child.a / child.b;
            break;
        }

        printf("\nChild sending result: %d %c %d = %d\n", child.a, child.operator, child.b, result_child);

        write(c_to_p_fds[1], &result_child, sizeof(int));

        exit(0);
    }

    return 0;
}