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
	char *line = NULL;
	size_t len = 0;
	ssize_t n = 0;
	char **word = NULL;
	int count = 0;

	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("$ ");
			fflush(stdout);
		}
		n = getline(&line, &len, stdin);
		if (n == -1)
		{
			if (isatty(STDIN_FILENO))
				putchar('\n');
			break;
		}
		count++;
		word = str_to_array(line);
		if (!word)
			break;
		if (!word[0])
		{
			free(word);
			continue;
		}
		new_process(word, av[0], count);
		free(word);
	}
	free(line);
	return (0);
}
