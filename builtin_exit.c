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
