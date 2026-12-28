#include "shell.h"

/**
 * main - mini shell: reads a command, splits it and executes it
 * @ac: number of arguments (unused)
 * @av: arguments array, av[0] is the name of the shell
 *
 * Description: environ is first replaced by a copy made with malloc, so
 * that setenv and unsetenv can change it; the copy is freed at the end.
 * The state of the shell is kept in a context_t, whose
 * address is passed to the built-ins. Each line is first looked up
 * among the built-ins: a built-in is run by the shell itself, and
 * stops the shell if it returns 1; any other command is run by
 * new_process. Empty lines are skipped, so they do not change the
 * exit status of the last command.
 * Return: the exit status of the last command run, or 0 if no command
 * was run
 */
int main(int ac __attribute__((unused)), char *av[])
{
	size_t len = 0;
	char *line = NULL;
	int (*func)(context_t *) = NULL;
	context_t ctx = {NULL, 0, NULL, 0}; /* status 0 if no command is run */

	ctx.name = av[0]; /* C89 refuses av[0] in the braces: not a constant */

	environ = copy_env();
	if (!environ)
		return (1);
	while (1)
	{
		if (read_line(&line, &len, &ctx.count) == -1)
			break;
		ctx.word = str_to_array(line);
		if (!ctx.word) /* malloc failed: stop the shell */
			break;
		if (ctx.word[0])
		{
			/* NULL if the command is not a built-in */
			func = find_builtin(ctx.word[0]);
			if (func)
			{
				/* 1: the built-in asks the shell to stop */
				if (func(&ctx) == 1)
				{
					/* break skips the free below */
					free(ctx.word);
					break;
				}
			}
			else
				/* not a built-in: search the PATH and fork */
				ctx.status = new_process(ctx.word, ctx.name, ctx.count);
		}
		free(ctx.word);
	}
	free(line);
	free_env(environ);
	return (ctx.status);
}
