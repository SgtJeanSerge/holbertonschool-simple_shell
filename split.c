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
