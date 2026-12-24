#include "shell.h"

/**
 * read_line - displays the prompt and reads the next line of input
 * @line: address of the buffer that receives the line (updated by getline)
 * @len: address of the size of the buffer (updated by getline)
 * @count: address of the line counter, incremented when a line is read
 *
 * Description: the prompt is displayed only in interactive mode.
 * On end-of-file in interactive mode, a new line is printed.
 * Return: the number of characters read, or -1 on end-of-file or failure
 */
ssize_t read_line(char **line, size_t *len, int *count)
{
	ssize_t n;

	if (isatty(STDIN_FILENO))
	{
		printf("$ ");
		fflush(stdout); /* no '\n' in the prompt: force display */
	}
	n = getline(line, len, stdin);
	if (n == -1) /* end-of-file (Ctrl+D, end of pipe) or error */
	{
		if (isatty(STDIN_FILENO))
			putchar('\n'); /* new line after Ctrl+D, like sh */
		return (-1);
	}
	(*count)++;
	return (n);
}
