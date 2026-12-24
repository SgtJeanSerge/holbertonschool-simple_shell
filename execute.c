#include "shell.h"

/**
 * new_process - finds a command, forks a child that executes it,
 * then waits for it
 * @word: NULL-terminated array of the command and its arguments,
 * passed as is to the program (word[0] is the name typed by the user)
 * @av: name of the shell (argv[0]), used in error messages
 * @count: number of the current line, used in error messages
 *
 * Description: the full path of the command is found with check_path.
 * If the command cannot be found, an error is printed and no child
 * is created.
 * Return: 0 on success, -1 if the line is empty, if the command
 * was not found or if fork fails
 */
int new_process(char **word, char *av, int count)
{
	pid_t child;
	int Status;
	char *path;

	if (!word[0]) /* empty line: nothing to run */
		return (-1);
	path = check_path(word[0]);
	if (!path)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", av, count, word[0]);
		return (-1);
	}
	child = fork();
	if (child == 0)
	{
		execve(path, word, environ);
		/* only reached if execve fails */
		fprintf(stderr, "%s: %d: %s: not found\n", av, count, word[0]);
		free(path);
		exit(127);
	}
	else if (child == -1)
	{
		perror("Error");
		free(path);
		return (-1);
	}
	else
		wait(&Status); /* parent: wait for the child to finish */
	free(path);
	return (0);
}
