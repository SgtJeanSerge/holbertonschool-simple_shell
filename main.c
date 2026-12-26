#include "shell.h"

/**
 * main - mini shell: reads a command, splits it and executes it
 * @ac: number of arguments (unused)
 * @av: arguments array, av[0] is the name of the shell
 *
 * Description: empty lines are not passed to new_process, so they do
 * not change the exit status of the last command.
 * Return: the exit status of the last command run, or 0 if no command
 * was run
 */
int main(int ac __attribute__((unused)), char *av[])
{
	int count = 0;
	int status = 0;
	size_t len = 0;
	char *line = NULL;
	char **word = NULL;

	while (1)
	{
		if (read_line(&line, &len, &count) == -1)
			break;
		word = str_to_array(line);
		if (!word) /* malloc failed: stop the shell */
			break;
		if (word[0])
			status = new_process(word, av[0], count);
		free(word);
	}
	free(line);
	return (status);
}
