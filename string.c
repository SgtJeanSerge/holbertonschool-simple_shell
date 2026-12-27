#include "shell.h"

/**
 * _strlen - counts the characters of a string
 * @s: the string
 *
 * Return: the number of characters, without the '\0'
 */
size_t _strlen(const char *s)
{
	size_t i;

	for (i = 0; s[i] != '\0'; i++)
		;
	return (i);
}

/**
 * _strcmp - compares two strings
 * @s1: the first string
 * @s2: the second string
 *
 * Return: 0 if the strings are identical, otherwise the difference between
 * the first two characters that differ
 */
int _strcmp(const char *s1, const char *s2)
{
	int i;

	for (i = 0; s1[i] != '\0' && s1[i] == s2[i]; i++)
		;
	return (s1[i] - s2[i]);
}

/**
 * _strcpy - copies a string, with its '\0'
 * @dest: where to copy, must be large enough
 * @src: the string to copy
 *
 * Return: dest
 */
char *_strcpy(char *dest, const char *src)
{
	int i;

	if (!dest)
		return (NULL);
	for (i = 0; src[i] != '\0'; i++)
	{
		dest[i] = src[i];
	}
	dest[i] = '\0';
	return (dest);
}

/**
 * _strcat - adds a string at the end of another one
 * @dest: the string to extend, must be large enough
 * @src: the string to add
 *
 * Return: dest
 */
char *_strcat(char *dest, const char *src)
{
	_strcpy(dest + _strlen(dest), src);
	return (dest);
}

/**
 * _strdup - copies a string into newly allocated memory
 * @s: the string to copy
 *
 * Return: the copy (malloc'ed, to be freed by the caller),
 * or NULL if the allocation fails
 */
char *_strdup(const char *s)
{
	char *cpy;
	int len;
	int i;

	len = _strlen(s);
	cpy = malloc(len + 1);
	if (!cpy)
		return (NULL);
	for (i = 0; s[i] != '\0'; i++)
	{
		cpy[i] = s[i];
	}
	cpy[i] = '\0';
	return (cpy);
}
