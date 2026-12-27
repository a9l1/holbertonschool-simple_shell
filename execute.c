
#include "main.h"

/**
 * execute_command - Executes a command in a child process
 * @args: Command and its arguments
 * @name: Shell program name
 * @line_number: Current command line number
 *
 * Return: Command exit status
 */
int execute_command(char **args, char *name, unsigned long line_number)
{
	pid_t pid;
	int status;
	char *command_path;

	command_path = find_command(args[0]);
	if (command_path == NULL)
	{
		fprintf(stderr, "%s: %lu: %s: not found\n",
			name, line_number, args[0]);
		return (127);
	}

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		free(command_path);
		return (1);
	}

	if (pid == 0)
	{
		execve(command_path, args, environ);
		perror(args[0]);
		free(command_path);
		_exit(126);
	}

	free(command_path);
	if (waitpid(pid, &status, 0) == -1)
	{
		perror("waitpid");
		return (1);
	}

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));

	return (1);
}

