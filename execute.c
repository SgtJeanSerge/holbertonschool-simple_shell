#include "shell.h"

/**
 * new_process - forks a child that executes a command, then waits for it
 * @word: NULL-terminated array, word[0] is the full path of the program
 * @av: name of the shell (argv[0]), used in error messages
 * @count: number of the current line, used in error messages
 *
 * Return: 0 on success, -1 if fork fails
 */
int new_process(char **word, char *av, int count)
{
	pid_t child;
	int Status;

	child = fork();
	if (child == 0)
	{
		execve(word[0], word, environ);
		fprintf(stderr, "%s: %d: %s: not found\n", av, count, word[0]);
		exit(127);
	}
	else if (child == -1)
	{
		perror("Error");
		return (-1);
	}
	else
		wait(&Status);
	return (0);
}
