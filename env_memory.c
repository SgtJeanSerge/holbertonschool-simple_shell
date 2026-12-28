#include "shell.h"

/**
 * copy_env - makes a copy of the environment, allocated with malloc
 *
 * Description: environ is prepared by the system before main, not by
 * malloc, so its strings cannot be freed and the array cannot grow.
 * The copy can be changed by setenv and unsetenv, then freed.
 * Return: the new NULL-terminated array, or NULL if malloc fails
 */
char **copy_env(void)
{
	int i = 0;
	char *var;
	char **env;

	while (environ[i])
		i++;
	env = malloc(sizeof(char *) * (i + 1));
	if (!env)
		return (NULL);
	for (i = 0; environ[i]; i++)
	{
		var = _strdup(environ[i]);
		if (!var)
		{
			env[i] = NULL;
			free_env(env);
			return (NULL);
		}
		env[i] = var;
	}
	env[i] = NULL;
	return (env);
}

/**
 * free_env - frees an environment made by copy_env
 * @env: the NULL-terminated array to free, with all its strings
 */
void free_env(char **env)
{
	int i;

	if (!env)
		return;
	for (i = 0; env[i]; i++)
		free(env[i]);
	free(env);
}
