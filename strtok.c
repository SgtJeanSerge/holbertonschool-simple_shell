#include "shell.h"

/**
 * _strtok - splits a string into words, one word per call
 * @str: the string to split (modified), or NULL to get the next word
 * @delim: the characters that separate the words
 *
 * Description: each separator found after a word is replaced by a '\0', so
 * the words point inside the string. The position is kept between the calls,
 * so only one string can be split at a time.
 * Return: the next word, or NULL if there are no more words
 */
char *_strtok(char *str, const char *delim)
{
	char *start;
	static char *next;

	if (str)
		next = str;
	if (!next)
		return (NULL);
	while (is_delim(*next, delim))
		next++;
	if (*next == '\0')
		return (NULL);
	start = next;
	while (*next != '\0' && !is_delim(*next, delim))
		next++;
	if (*next != '\0')
	{
		*next = '\0';
		next++;
	}
	return (start);

}

/**
 * is_delim - checks whether a character is a separator
 * @c: the character to check
 * @delim: the separators
 *
 * Return: 1 if c is one of the separators, 0 otherwise
 */
int is_delim(char c, const char *delim)
{
	int i;

	for (i = 0; delim[i] != '\0'; i++)
	{
		if (c == delim[i])
			return (1);
	}
	return (0);
}
