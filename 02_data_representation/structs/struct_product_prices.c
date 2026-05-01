#include <stdio.h>

struct Product
{
    char name[30];
    float prices[7];
    float average;
};

void init_product(struct Product *store, int n);
int max_average(struct Product *store, int n);
void print_product(struct Product m);

int main()
{
    int size = 4;
    int max_index = 0;
    struct Product store[size];

    init_product(store, size);
    max_index = max_average(store, size);

    print_product(store[max_index]);

    return 0;
}

void init_product(struct Product *store, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("Please input name of the store!\n");
        scanf("%s", store[i].name);

        printf("Please input prices for the product!\n");
        for (int j = 0; j < 7; j++)
        {
            printf("%d", j + 1);
            scanf("%f", &store[i].prices[j]);
        }
    }
}

int max_average(struct Product *store, int n)
{
    for (int i = 0; i < n; i++)
    {
        float product_average = 0;
        for (int j = 0; j < 7; j++)
        {
            product_average += store[i].prices[j];
        }
        store[i].average = product_average / 7;
    }

    int max_average_index = 0;
    for (int i = 1; i < n; i++)
    {
        if (store[max_average_index].average < store[i].average)
        {
            max_average_index = i;
        }
    }

    return max_average_index;
}

void print_product(struct Product m)
{
    printf("The most expencsive product's name is %s\n", m.name);

    printf("Product's average is %.2f\n", m.average);

    printf("Product's prices are: ");
    for (int i = 0; i < 7; i++)
    {
        printf("%.2f ", m.prices[i]);
    }
    printf("\n");
}