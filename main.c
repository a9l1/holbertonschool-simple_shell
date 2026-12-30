
#include "main.h"

/**
 * print_env - Prints the current environment
 *
 * Return: Always 0
 */
static int print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);

	return (0);
}

/**
 * main - Entry point of the simple shell
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: Last command exit status
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **args;
	size_t len = 0;
	ssize_t nread;
	unsigned long line_number = 0;
	int status = 0;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("#cisfun$ ");
			fflush(stdout);
		}

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (isatty(STDIN_FILENO))
				printf("\n");
			break;
		}

		line_number++;
		args = parse_line(line);
		if (args == NULL)
			continue;

		if (args[0] != NULL && strcmp(args[0], "exit") == 0)
		{
			free(args);
			break;
		}

		if (args[0] != NULL)
		{
			if (strcmp(args[0], "env") == 0)
				status = print_env();
			else
				status = execute_command(args, argv[0], line_number);
		}
		free(args);
	}
	free(line);
	return (status);
}

