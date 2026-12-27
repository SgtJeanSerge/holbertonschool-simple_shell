#include "shell.h"

/**
 * _getenv - gets the value of an environment variable (without getenv)
 * @name: the name of the variable to look for
 *
 * Return: a pointer to the value inside the environment,
 * or NULL if the variable is not found
 */
char *_getenv(const char *name)
{
	int len;
	int j;
	int n;
	char *value;

	if (!name)
		return (NULL);
	len = _strlen(name);
	j = 0;
	while (environ[j])
	{
		n = _strncmp(name, environ[j], len);
		/* check the '=' so that "PATH" does not match "PATHX=..." */
		if (n == 0 && environ[j][len] == '=')
		{
			value = environ[j] + len + 1; /* skip name and '=' */
			return (value);
		}
		j++;
	}
	return (NULL);
}
