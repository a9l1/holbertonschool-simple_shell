
#include "main.h"

/**
 * count_args - Counts arguments in a command line
 * @line: The command line
 *
 * Return: Number of arguments
 */
static size_t count_args(char *line)
{
	size_t count = 0;
	int in_arg = 0;

	while (*line)
	{
		if (*line == ' ' || *line == '\t' || *line == '\n')
			in_arg = 0;
		else if (in_arg == 0)
		{
			count++;
			in_arg = 1;
		}
		line++;
	}
	return (count);
}

/**
 * parse_line - Splits a command line into arguments
 * @line: The command line entered by the user
 *
 * Return: Array of arguments, or NULL on failure
 */
char **parse_line(char *line)
{
	char **args;
	char *token;
	size_t count, i = 0;

	count = count_args(line);
	args = malloc(sizeof(char *) * (count + 1));
	if (args == NULL)
		return (NULL);

	token = strtok(line, " \t\n");
	while (token != NULL)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, " \t\n");
	}

	args[i] = NULL;
	return (args);
}

