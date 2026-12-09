#include <stdio.h>

/**
 * clear_input - Discards remaining characters in stdin up to newline or EOF
 */
void clear_input(void)
{
	int c;

	while ((c = getchar()) != '\n' && c != EOF)
		;
}

/**
 * read_number - Prompts and reads a valid number from stdin
 * @prompt: The prompt string to display
 * @num: Pointer to store the read number
 *
 * Return: 1 on success, 0 on EOF
 */
int read_number(const char *prompt, double *num)
{
	int res;

	while (1)
	{
		printf("%s", prompt);
		res = scanf("%lf", num);
		if (res == 1)
			return (1);
		if (res == EOF)
			return (0);
		clear_input();
		printf("Invalid number\n");
	}
}

/**
 * main - Entry point for the Simple Calculator
 *
 * Return: Always 0 (Success)
 */
int main(void)
{
	int choice, res;
	double a, b;

	printf("Simple Calculator\n");

	while (1)
	{
		printf("1) Add\n");
		printf("2) Subtract\n");
		printf("3) Multiply\n");
		printf("4) Divide\n");
		printf("0) Quit\n");
		printf("Choice: ");

		res = scanf("%d", &choice);
		if (res == EOF)
			break;
		if (res != 1)
		{
			clear_input();
			printf("Invalid choice\n");
			continue;
		}

		if (choice == 0)
		{
			printf("Bye!\n");
			break;
		}
		else if (choice >= 1 && choice <= 4)
		{
			if (!read_number("A: ", &a) || !read_number("B: ", &b))
				break;
			if (choice == 1)
				printf("Result: %g\n", a + b);
			else if (choice == 2)
				printf("Result: %g\n", a - b);
			else if (choice == 3)
				printf("Result: %g\n", a * b);
			else if (b == 0)
				printf("Error: division by zero\n");
			else
				printf("Result: %g\n", a / b);
		}
		else
		{
			printf("Invalid choice\n");
		}
	}

	return (0);
}
