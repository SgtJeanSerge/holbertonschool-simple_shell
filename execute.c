#include "shell.h"

/**
 * new_process - forks a child that executes a command, then waits for it
 * @word: NULL-terminated array, word[0] is the full path of the program
 *
 * Return: 0 on success, -1 if fork fails
 */
int new_process(char **word)
{
	pid_t child;
	int Status;

	child = fork();
	if (child == 0)
	{
		execve(word[0], word, environ);
		perror("Error");
		exit(1);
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
