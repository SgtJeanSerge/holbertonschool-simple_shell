#include "shell.h"

/**
 * str_to_array - splits a line into an array of words
 * @line: the line to split (modified by strtok)
 *
 * Return: a NULL-terminated array of words, or NULL on failure
 */
char **str_to_array(char *line)
{
	char **word;
	int i = 0;
	int count = 1;

	if (!line)
		return (NULL);
	while (line[i] != '\0')
	{
		if (line[i] == ' ')
			count++;
		i++;
	}
	i = 0;
	word = malloc(sizeof(char *) * (count + 1));
	if (!word)
		return (NULL);
	word[i] = strtok(line, " \n");
	while (word[i] != NULL)
	{
		i++;
		word[i] = strtok(NULL, " \n");
	}
	return (word);
}
