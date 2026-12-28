#include "shell.h"

/**
 * read_line - displays the prompt and reads the next line of input
 * @line: address of the buffer that receives the line (updated by _getline)
 * @len: address of the size of the buffer (updated by _getline)
 * @count: address of the line counter, incremented when a line is read
 *
 * Description: in interactive mode only, Ctrl+C is set to call
 * handle_sigint instead of killing the shell, and the prompt is displayed.
 * On end-of-file in interactive mode, a new line is printed.
 * Return: the number of characters read, or -1 on end-of-file or failure
 */
ssize_t read_line(char **line, size_t *len, int *count)
{
	ssize_t n;

	if (isatty(STDIN_FILENO))
	{
		signal(SIGINT, handle_sigint);
		printf("$ ");
		fflush(stdout); /* no '\n' in the prompt: force display */
	}
	n = _getline(line, len, STDIN_FILENO);
	if (n == -1) /* end-of-file (Ctrl+D, end of pipe) or error */
	{
		if (isatty(STDIN_FILENO))
			putchar('\n'); /* new line after Ctrl+D, like sh */
		return (-1);
	}
	(*count)++;
	return (n);
}

/**
 * _getline - reads one line from a file descriptor (without getline)
 * @line: address of the line, allocated here if it is NULL
 * @len: address of the allocated size of the line
 * @fd: file descriptor to read from
 *
 * Description: the '\n' is kept at the end of the line. The line grows when
 * needed and is reused by the next call; it must be freed by the caller.
 * Return: the number of characters read, or -1 on end-of-file or failure
 */
ssize_t _getline(char **line, size_t *len, int fd)
{
	int c = 0;
	size_t i = 0;

	if (!*line)
	{
		*line = malloc(READ_BUF_SIZE);
		if (!*line)
			return (-1);
		*len = READ_BUF_SIZE;
	}
	while (c != '\n')
	{
		if (i == *len - 1) /* keep one byte for the '\0' */
		{
			if (grow_line(line, len) == -1)
				return (-1);
		}
		c = read_char(fd);
		if (c == -1)
		{
			if (i == 0)
				return (-1);
			break; /* last line without '\n': return it anyway */
		}
		(*line)[i] = c;
		i++;
	}
	(*line)[i] = '\0';
	return (i);
}

/**
 * grow_line - doubles the allocated size of a line, keeping its content
 * @line: address of the line, replaced by the new one
 * @len: address of the allocated size, updated
 *
 * Return: 0 on success, or -1 if the allocation fails (line unchanged)
 */
int grow_line(char **line, size_t *len)
{
	char *tmp;

	tmp = malloc(*len * 2);
	if (!tmp)
		return (-1);
	_memcpy(tmp, *line, *len);
	free(*line);
	*line = tmp;
	*len = *len * 2;
	return (0);
}

/**
 * read_char - gives the next character of a file descriptor
 * @fd: file descriptor to read from
 *
 * Description: characters are read by blocks into a static buffer, and read
 * is called again only when the whole block has been given. The buffer is
 * shared by all calls, so only one file descriptor can be read at a time.
 * Return: the character (0 to 255), or -1 on end-of-file or failure
 */
int read_char(int fd)
{
	static int i;
	static char buf[READ_BUF_SIZE];
	static int n;
	unsigned char c; /* unsigned: byte 255 must not look like -1 */

	if (i == n) /* the whole block has been given */
	{
		i = 0;
		n = read(fd, buf, READ_BUF_SIZE);
		if (n <= 0)
		{
			n = 0;
			return (-1);
		}
	}
	c = buf[i];
	i++;
	return (c);
}
