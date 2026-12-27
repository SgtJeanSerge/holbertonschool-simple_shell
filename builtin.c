#include "shell.h"

/**
 * exit_call - runs the exit built-in: asks the shell to stop
 * @ctx: state of the shell, whose status becomes the exit status
 *
 * Description: "exit n" sets the status to n, or to 2 with an error
 * message if n is not a valid number. Without an argument, the status
 * of the last command is kept.
 * Return: 1, so that main stops the shell
 */
int exit_call(context_t *ctx)
{
	int n;

	if (ctx->word[1])
	{
		n = _atoi(ctx->word[1]);
		if (n == -1)
		{
			fprintf(stderr, "%s: %d: exit: Illegal number: %s\n",
ctx->name, ctx->count, ctx->word[1]);
			ctx->status = 2;
		}
		else
			ctx->status = n;
	}
	return (1);
}

/**
 * env_call - runs the env built-in: prints the current environment
 * @ctx: state of the shell, whose status is set to 0 (success)
 *
 * Description: stdout is flushed at the end, so that the environment
 * is printed before the output of the next commands, even in a pipe.
 * Return: 0, so that main continues
 */
int env_call(context_t *ctx)
{
	int i;

	ctx->status = 0;

	for (i = 0; environ[i]; i++)
	{
		printf("%s\n", environ[i]);
	}
	fflush(stdout);
	return (0);
}

