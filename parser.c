#include "main.h"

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
	int i = 0;

	args = malloc(sizeof(char *) * 64);
	if (args == NULL)
		return (NULL);

	token = strtok(line, " \t\n");
	while (token != NULL && i < 63)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, " \t\n");
	}

	args[i] = NULL;
	return (args);
}
