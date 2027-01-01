#include "shell.h"

/**
 * find_builtin - looks for a built-in command by its name
 * @word: the command typed by the user (first word of the line)
 *
 * Return: a pointer to the function that runs the built-in,
 * or NULL if the command is not a built-in
 */
int (*find_builtin(char *word))(context_t *ctx)
{
	builtin_t builtins[] = {
		{"exit", exit_call},
		{"env", env_call},
		{"unsetenv", unsetenv_call},
		{"setenv", setenv_call},
		{"cd", cd_call},
		{NULL, NULL}
	};
	int i;

	for (i = 0; builtins[i].command; i++)
	{
		if (_strcmp(builtins[i].command, word) == 0)
			return (builtins[i].func);
	}
	return (NULL);
}
