#include "shell.h"

/**
 * _strncmp - compares the first characters of two strings
 * @s1: the first string
 * @s2: the second string
 * @n: maximum number of characters to compare
 *
 * Return: 0 if these characters are identical, otherwise the difference
 * between the first two characters that differ
 */
int _strncmp(const char *s1, const char *s2, size_t n)
{
	size_t i;

	for (i = 0; i < n; i++)
	{
		if (s1[i] != s2[i])
			return (s1[i] - s2[i]);
		if (s1[i] == '\0')
			return (0);
	}
	return (0);
}

/**
 * _memcpy - copies bytes from one memory area to another
 * @dest: where to copy, must not overlap src
 * @src: the area to copy
 * @n: number of bytes to copy
 *
 * Return: dest
 */
void *_memcpy(void *dest, const void *src, size_t n)
{
	size_t i;
	char *d = dest;
	const char *s = src;

	for (i = 0; i < n; i++)
	{
		d[i] = s[i];
	}
	return (dest);
}
