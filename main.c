#include "main.h"

/**
 * main - Entry point of the simple shell
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: Always 0
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **args;
	size_t len = 0;
	ssize_t nread;

	(void)argc;
	(void)argv;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			printf("#cisfun$ ");

		nread = getline(&line, &len, stdin);

		if (nread == -1)
		{
			if (isatty(STDIN_FILENO))
				printf("\n");
			break;
		}

		args = parse_line(line);
		if (args != NULL)
		{
			if (args[0] != NULL)
				execute_command(args);

			free(args);
		}
	}

	free(line);
	return (0);
}
