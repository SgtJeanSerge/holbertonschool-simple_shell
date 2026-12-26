#include "shell.h"

/**
 * new_process - finds a command, forks a child that executes it,
 * then waits for it
 * @word: NULL-terminated array of the command and its arguments,
 * passed as is to the program (word[0] is the name typed by the user)
 * @name: name of the shell (argv[0]), used in error messages
 * @count: number of the current line, used in error messages
 *
 * Description: the full path of the command is found with check_path.
 * If the command cannot be found, an error is printed and no child
 * is created.
 * The line must not be empty: word[0] must not be NULL.
 * Return: the exit status of the command, 127 if the command was not
 * found, 128 if fork fails, or 129 if the child was killed by a signal
 */
int new_process(char **word, char *name, int count)
{
	pid_t child;
	int status;
	char *path;

	path = check_path(word[0]);
	if (!path)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", name, count, word[0]);
		return (127);
	}
	child = fork();
	if (child == 0) /* child: becomes the command */
	{
		execve(path, word, environ);
		/* only reached if execve fails */
		fprintf(stderr, "%s: %d: %s: not found\n", name, count, word[0]);
		free(path);
		exit(127);
	}
	else if (child == -1)
	{
		perror("Error");
		free(path);
		return (128);
	}
	else
	{
		wait(&status); /* parent: wait for the child to finish */
		if (WIFEXITED(status)) /* the child ended with exit or return */
			/* take the exit code out of the raw status */
			status = WEXITSTATUS(status);
		else /* killed by a signal: no exit code */
		{
			free(path);
			return (129);
		}
	}
	free(path);
	return (status);
}
