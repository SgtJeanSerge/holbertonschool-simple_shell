#include "shell.h"

/**
 * main - mini shell: reads a command, splits it and executes it
 * @ac: number of arguments (unused)
 * @av: arguments array, av[0] is the name of the shell
 *
 * Return: Always 0
 */
int main(int ac __attribute__((unused)), char *av[])
{
	int count = 0;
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
		new_process(word, av[0], count);
		free(word);
	}
	free(line);
	return (0);
}
