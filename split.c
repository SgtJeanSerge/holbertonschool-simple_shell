#include "shell.h"

/**
 * str_to_array - splits a line into an array of words
 * @line: the line to split (modified by _strtok)
 *
 * Return: a NULL-terminated array of words, or NULL on failure
 */
char **str_to_array(char *line)
{
	char **word;
	int i = 0;
	int count = 1; /* at least one word, plus one per separator */

	if (!line)
		return (NULL);
	while (line[i] != '\0')
	{
		if (line[i] == ' ' || line[i] == '\t')
			count++;
		i++;
	}
	i = 0;
	word = malloc(sizeof(char *) * (count + 1)); /* +1 for the NULL */
	if (!word)
		return (NULL);
	/* _strtok cuts line in place: the words point inside line */
	word[i] = _strtok(line, " \n\t");
	while (word[i] != NULL)
	{
		i++;
		word[i] = _strtok(NULL, " \n\t");
	}
	return (word);
}

/**
 * split_commands - cuts the next command of a line, up to its separator
 * @cursor: address of the position in the line; it is moved past the
 * separator, so that the next call starts on the next command
 *
 * Description: the separators are ';', "&&" and "||". The separator found
 * is replaced by '\0', so the command that started at *cursor is now a
 * string of its own, inside the line: no copy is made. A single '&' or
 * '|' is not a separator.
 * Return: the separator found (';', '&' or '|'), or 0 if the end of the
 * line is reached: the command at *cursor is then the last one
 */
char split_commands(char **cursor)
{
	int i = 0;

	if (!cursor)
		return (0);
	while ((*cursor)[i] != '\0')
	{
		if ((*cursor)[i] == ';')
		{
			(*cursor)[i] = '\0';
			*cursor += i + 1; /* skips the command and the ';' */
			return (';');
		}
		if ((*cursor)[i] == '&' && (*cursor)[i + 1] == '&')
		{
			/* one '\0' is enough: the 2nd '&' is skipped, never read */
			(*cursor)[i] = '\0';
			*cursor += i + 2;
			return ('&');
		}
		if ((*cursor)[i] == '|' && (*cursor)[i + 1] == '|')
		{
			(*cursor)[i] = '\0';
			*cursor += i + 2;
			return ('|');
		}
		i++;
	}
	return (0);
}
