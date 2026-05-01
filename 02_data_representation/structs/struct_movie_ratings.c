#include <stdio.h>

struct Movie
{
    char title[50];
    unsigned int ratings[5];
    int average;
};

void init_movies(struct Movie *films, int n);
int max_average(struct Movie *films, int n);
void print_movie(struct Movie m);

int main()
{
    int size = 6;
    int max_index = 0;
    struct Movie films[size];

    init_movies(films, size);
    max_index = max_average(films, size);

    print_movie(films[max_index]);

    return 0;
}

void init_movies(struct Movie *films, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("Please input title of the movie!\n");
        scanf("%s", films[i].title);

        printf("Please input ratings for film!\n");
        for (int j = 0; j < 5; j++)
        {
            printf("%d", j + 1);
            scanf("%d", &films[i].ratings[j]);
        }
    }
}

int max_average(struct Movie *films, int n)
{
    for (int i = 0; i < n; i++)
    {
        int film_average = 0;
        for (int j = 0; j < 5; j++)
        {
            film_average += films[i].ratings[j];
        }
        films[i].average = film_average / 5;
    }

    int max_average_index = 0;
    for (int i = 1; i < n; i++)
    {
        if (films[max_average_index].average < films[i].average)
        {
            max_average_index = i;
        }
    }

    return max_average_index;
}

void print_movie(struct Movie m)
{
    printf("The most famous film's title is %s\n", m.title);

    printf("Film's average is %d\n", m.average);

    printf("The films ratings are: ");
    for (int i = 0; i < 5; i++)
    {
        printf("%d ", m.ratings[i]);
    }
    printf("\n");
}