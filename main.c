#include "shell.h"

/**
 * main - mini shell: reads lines and runs their commands
 * @ac: number of arguments (unused)
 * @av: arguments array, av[0] is the name of the shell
 *
 * Description: environ is first replaced by a copy made with malloc, so
 * that setenv and unsetenv can change it; the copy is freed at the end.
 * The state of the shell is kept in a context_t, whose address is
 * passed to run_line. Each line read is given to run_line, which runs
 * its commands, separated by ';', && or ||; the shell stops at the end of the
 * input, or when run_line returns 1 (exit, or malloc failure).
 * Return: the exit status of the last command run, or 0 if no command
 * was run
 */
int main(int ac __attribute__((unused)), char *av[])
{
	size_t len = 0;
	char *line = NULL;
	context_t ctx = {NULL, 0, NULL, 0}; /* status 0 if no command is run */

	ctx.name = av[0]; /* C89 refuses av[0] in the braces: not a constant */
	environ = copy_env();
	if (!environ)
		return (1);
	while (1)
	{
		if (read_line(&line, &len, &ctx.count) == -1)
			break;
		if (run_line(&ctx, line) == 1)
			break;
	}
	free(line);
	free_env(environ);
	return (ctx.status);
}
