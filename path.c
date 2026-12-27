
#include "main.h"

/**
 * get_path - Finds PATH in the environment
 *
 * Return: PATH value or NULL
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
 * is_executable - Checks if a file is executable
 * @path: File path
 *
 * Return: 1 if executable, otherwise 0
 */
static int is_executable(char *path)
{
	struct stat st;

	if (stat(path, &st) == -1)
		return (0);
	if (!S_ISREG(st.st_mode))
		return (0);
	return (access(path, X_OK) == 0);
}

/**
 * build_path - Builds a command path
 * @dir: Directory from PATH
 * @len: Directory length
 * @command: Command name
 *
 * Return: Allocated path or NULL
 */
static char *build_path(char *dir, size_t len, char *command)
{
	char *path;

	if (len == 0)
	{
		dir = ".";
		len = 1;
	}
	path = malloc(len + strlen(command) + 2);
	if (path == NULL)
		return (NULL);

	memcpy(path, dir, len);
	path[len] = '/';
	strcpy(path + len + 1, command);

	return (path);
}

/**
 * find_command - Searches for a command in PATH
 * @command: Command name
 *
 * Return: Allocated command path or NULL
 */
char *find_command(char *command)
{
	char *dir, *end, *path;
	size_t len;

	if (strchr(command, '/') != NULL)
	{
		if (is_executable(command))
			return (strdup(command));
		return (NULL);
	}

	dir = get_path();
	if (dir == NULL)
		return (NULL);

	while (1)
	{
		end = strchr(dir, ':');
		len = end ? (size_t)(end - dir) : strlen(dir);

		path = build_path(dir, len, command);
		if (path == NULL)
			return (NULL);
		if (is_executable(path))
			return (path);

		free(path);
		if (end == NULL)
			break;
		dir = end + 1;
	}
	return (NULL);
}

