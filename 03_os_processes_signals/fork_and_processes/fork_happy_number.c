#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int get_number(int);
int happy_number(int);

int main()
{
	int number = 0;

	printf("Please input a number\n");
	scanf("%d", &number);

	while (number <= 0)
	{
		printf("The number must positive!\n");
		scanf("%d", &number);
	}

	if (number == 1)
	{
		printf("Number 1 is a happy number!\n");
		exit(0);
	}

	int result = happy_number(number);

	if (result == 0)
	{
		printf("Number %d is a happy number\n", number);
	}
	else if (result == 1)
	{
		printf("Number %d is not a happy number\n", number);
	}
	else
	{
		printf("Something went wrong!\n");
		exit(1);
	}

	return (0);
}

int get_number(int num)
{
	int sum = 0;
	while (num != 0)
	{
		int digit = num % 10;
		sum += digit * digit;
		num /= 10;
	}

	return (sum);
}

int happy_number(int num)
{
	int slow = 0;
	int fast = 0;

	slow = num;
	fast = get_number(num);

	while (fast != 1 && slow != fast)
	{
		slow = get_number(slow);
		fast = get_number(get_number(fast));
	}

	if (fast == 1)
	{
		return 0;
	}
	else
	{
		return 1;
	}
}
