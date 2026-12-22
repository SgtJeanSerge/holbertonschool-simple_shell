#include "shell.h"

/**
 * main - mini shell: reads a command, splits it and executes it
 *
 * Return: Always 0
 */
int main(void)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t n = 0;
	char **word = NULL;

	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("$ ");
			fflush(stdout);
		}
		n = getline(&line, &len, stdin);
		if (n == -1)
			break;
		word = str_to_array(line);
		if (!word)
			break;
		if (!word[0])
		{
			free(word);
			continue;
		}
		new_process(word);
		free(word);
	}
	free(line);
	return (0);
}
