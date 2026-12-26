#include "shell.h"

/**
 * exit_call - runs the exit built-in: asks the shell to stop
 * @ctx: state of the shell (unused: the shell exits with the status
 * of the last command, already kept in ctx->status)
 *
 * Return: 1, so that main stops the shell
 */
int exit_call(context_t *ctx __attribute__((unused)))
{
	return (1);
}

