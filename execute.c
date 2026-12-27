#include "main.h"

/**
 * get_path - Finds the PATH variable in the environment
 *
 * Return: PATH value, or NULL if not found
 */
static char *get_path(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * build_path - Builds a full command path
 * @dir: Directory from PATH
 * @command: Command name
 *
 * Return: Allocated full path, or NULL on failure
 */
static char *build_path(char *dir, char *command)
{
	char *path;
	int size;

	size = strlen(dir) + strlen(command) + 2;
	path = malloc(size);
	if (path == NULL)
		return (NULL);

	strcpy(path, dir);
	strcat(path, "/");
	strcat(path, command);

	return (path);
}

/**
 * find_command - Searches for a command in PATH
 * @command: Command name
 *
 * Return: Full command path, or NULL if not found
 */
static char *find_command(char *command)
{
	char *path_value, *path_copy, *dir, *full_path;

	if (strchr(command, '/') != NULL)
		return (build_path("", command) + 1);

	path_value = get_path();
	if (path_value == NULL)
		return (NULL);

	path_copy = malloc(strlen(path_value) + 1);
	if (path_copy == NULL)
		return (NULL);

	strcpy(path_copy, path_value);
	dir = strtok(path_copy, ":");

	while (dir != NULL)
	{
		full_path = build_path(dir, command);
		if (full_path == NULL)
		{
			free(path_copy);
			return (NULL);
		}

		if (access(full_path, X_OK) == 0)
		{
			free(path_copy);
			return (full_path);
		}

		free(full_path);
		dir = strtok(NULL, ":");
	}

	free(path_copy);
	return (NULL);
}

/**
 * execute_command - Executes a command in a child process
 * @args: Array containing the command and its arguments
 */
void execute_command(char **args)
{
	pid_t pid;
	int status;
	char *command_path;

	if (args == NULL || args[0] == NULL)
		return;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return;
	}

	if (pid == 0)
	{
		command_path = find_command(args[0]);
		if (command_path == NULL)
		{
			fprintf(stderr, "%s: command not found\n", args[0]);
			_exit(127);
		}

		execve(command_path, args, environ);
		perror(args[0]);
		free(command_path);
		_exit(127);
	}
	else if (waitpid(pid, &status, 0) == -1)
		perror("waitpid");
}
