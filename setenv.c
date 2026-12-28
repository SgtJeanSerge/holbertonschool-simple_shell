#include "shell.h"

/**
 * _setenv - changes or adds an environment variable (without setenv)
 * @name: the name of the variable
 * @value: the value to give to the variable
 *
 * Description: the name must not be empty nor contain a '='. If the
 * variable exists, its old string is freed and replaced; otherwise the
 * new string is added at the end of the environment by add_var.
 * Return: 0 on success, -1 on error (invalid name or malloc failure)
 */
int _setenv(char *name, char *value)
{
	int var_index;
	char *fullline;
	int i;

	if (!name || !value || !*name)
		return (-1);
	for (i = 0; name[i]; i++)
	{
		if (name[i] == '=')
			return (-1);
	}
	var_index = find_index(name);
	fullline = build_var(name, value);
	if (!fullline)
		return (-1);
	if (var_index != -1)
	{
		free(environ[var_index]);
		environ[var_index] = fullline;
		return (0);
	}
	else
	{
		if (add_var(fullline) == -1)
		{
			free(fullline); /* not stored in environ: would be lost */
			return (-1);
		}
	}
	return (0);
}

/**
 * add_var - adds a "name=value" string at the end of the environment
 * @var: the string to add (allocated with malloc)
 *
 * Description: environ is replaced by a new array one case bigger;
 * the old array is freed, but not its strings, which are kept.
 * Return: 0 on success, -1 if malloc fails
 */
int add_var(char *var)
{
	char **new_env;
	int n = 0;
	int i;

	while (environ[n])
		n++;
	new_env = malloc((n + 2) * sizeof(char *));
	if (!new_env)
		return (-1);
	for (i = 0; i < n; i++)
		new_env[i] = environ[i];
	new_env[n] = var;
	new_env[n + 1] = NULL;
	free(environ); /* the array only: its strings are now in new_env */
	environ = new_env;
	return (0);
}

/**
 * _unsetenv - deletes a variable from the environment (without unsetenv)
 * @name: the name of the variable to delete
 *
 * Description: the string of the variable is freed, then the next ones
 * are moved one case to the left, the NULL included.
 * Return: 0 on success (or if the variable does not exist), -1 on error
 */
int _unsetenv(char *name)
{
	int var_index;
	int i;

	if (!name)
		return (-1);
	var_index = find_index(name);
	if (var_index == -1)
		return (0);
	i = var_index;
	free(environ[i]);
	while (environ[i + 1])
	{
		environ[i] = environ[i + 1];
		i++;
	}
	environ[i] = NULL;
	return (0);
}
