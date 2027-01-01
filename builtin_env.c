#include "shell.h"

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

/**
 * setenv_call - runs the setenv built-in: "setenv VARIABLE VALUE"
 * @ctx: state of the shell, whose status is set to 0, or 2 on failure
 *
 * Description: creates the variable, or changes its value if it exists.
 * On failure (wrong number of arguments, invalid name, malloc failure),
 * an error message is printed on stderr.
 * Return: 0, so that main continues
 */
int setenv_call(context_t *ctx)
{
	if (!ctx->word[1] || !ctx->word[2] || ctx->word[3])
	{
		fprintf(stderr, "%s: %d: %s: usage: setenv VARIABLE VALUE\n",
ctx->name, ctx->count, ctx->word[0]);
		ctx->status = 2;
		return (0);
	}
	if (_setenv(ctx->word[1], ctx->word[2]) == -1)
	{
		fprintf(stderr, "%s: %d: %s: cannot set %s\n",
ctx->name, ctx->count, ctx->word[0], ctx->word[1]);
		ctx->status = 2;
		return (0);
	}
	ctx->status = 0;
	return (0);
}

/**
 * unsetenv_call - runs the unsetenv built-in: "unsetenv VARIABLE"
 * @ctx: state of the shell, whose status is set to 0, or 2 on failure
 *
 * Description: removes the variable; removing a variable that does not
 * exist is not an error. On failure (wrong number of arguments), an error
 * message is printed on stderr.
 * Return: 0, so that main continues
 */
int unsetenv_call(context_t *ctx)
{
	if (!ctx->word[1] || ctx->word[2])
	{
		fprintf(stderr, "%s: %d: %s: usage: unsetenv VARIABLE\n",
ctx->name, ctx->count, ctx->word[0]);
		ctx->status = 2;
		return (0);
	}
	_unsetenv(ctx->word[1]);
	ctx->status = 0;
	return (0);
}
