#include "shell.h"

/**
 * _atoi - converts a string of digits into an integer
 * @s: string to convert
 *
 * Description: unlike atoi, the whole string must be a number: a string
 * that is empty or contains anything other than digits is refused.
 * Return: the number, or -1 if the string is not a valid number
 */
int _atoi(const char *s)
{
	int n = 0;
	int i;

	if (!s || !*s)
		return (-1);
	for (i = 0; s[i] != '\0'; i++)
	{
		if (s[i] < '0' || s[i] > '9')
			return (-1);
		if (n > (INT_MAX - (s[i] - '0')) / 10)
			return (-1);
		n = n * 10 + (s[i] - '0');
	}
	return (n);
}
