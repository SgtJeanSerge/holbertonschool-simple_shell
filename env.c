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

/**
 * find_index - finds the index of a variable in the environment
 * @name: the name of the variable to look for
 *
 * Return: the index of the variable in environ, or -1 if not found
 */
int find_index(char *name)
{
	int j = 0;
	int len;
	int n;

	if (!name)
		return (-1);
	len = _strlen(name);
	while (environ[j])
	{
		n = _strncmp(name, environ[j], len);
		if (n == 0 && environ[j][len] == '=')
		{
			return (j);
		}
		j++;
	}
	return (-1);
}

/**
 * build_var - builds a "name=value" string
 * @name: the name of the variable
 * @value: the value of the variable
 *
 * Return: the new string (malloc'ed), or NULL on failure
 */
char *build_var(char *name, char *value)
{
	char *var;

	if (!name || !value)
		return (NULL);
	var = malloc(_strlen(name) + _strlen(value) + 2);
	if (!var)
		return (NULL);
	_strcpy(var, name);
	_strcat(var, "=");
	_strcat(var, value);
	return (var);
}
