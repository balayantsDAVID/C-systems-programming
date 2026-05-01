#include <stdio.h>

struct Player
{
    char name[50];
    unsigned int goals[10];
    unsigned int totalGoals;
};

void init_team(struct Player *team, int size);
void max_goals(struct Player *team, int size);
void print_max_player(struct Player *team, int size);

int main()
{
    int size = 4;
    struct Player team[size];

    init_team(team, size);
    max_goals(team, size);

    print_max_player(team, size);

    return 0;
}

void init_team(struct Player *team, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("Please input name of the player!\n");
        scanf("%s", team[i].name);

        printf("Please input goals of the player!\n");
        for (int j = 0; j < 10; j++)
        {
            printf("%d", j + 1);
            scanf("%d", &team[i].goals[j]);
        }
    }
}

void max_goals(struct Player *team, int size)
{
    for (int i = 0; i < size; i++)
    {
        int goal_average = 0;
        for (int j = 0; j < 10; j++)
        {
            goal_average += team[i].goals[j];
        }
        team[i].totalGoals = goal_average;
    }
}

void print_max_player(struct Player *team, int size)
{
    int max_average_index = 0;
    for (int i = 1; i < size; i++)
    {
        if (team[max_average_index].totalGoals < team[i].totalGoals)
        {
            max_average_index = i;
        }
    }

    printf("The best player's name is: %s\n", team[max_average_index].name);
    printf("His total goals are: %d\n", team[max_average_index].totalGoals);
    printf("His goals are: ");
    for (int j = 0; j < 10; j++)
    {
        printf("%d", team[max_average_index].goals[j]);
    }
    printf("\n");
}