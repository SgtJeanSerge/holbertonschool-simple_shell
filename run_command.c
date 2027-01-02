#include "shell.h"

/**
 * run_line - runs the commands of a line, separated by ';', && or ||
 * @ctx: state of the shell, passed to each command
 * @line: the line read, cut in place by split_commands
 *
 * Description: the commands are cut one at a time, from left to right.
 * The first one is always run. Each separator then decides whether the
 * command after it runs: always after ';', after "&&" only if the
 * status of the last command run is 0, after "||" only if it is not.
 * The decision is taken before the next command is cut, because
 * split_commands replaces the separator with the next one. A command
 * that is not run does not change the status.
 * Return: 1 if the shell must stop (exit, or malloc failure), 0 otherwise
 */
int run_line(context_t *ctx, char *line)
{
	char *cursor = line; /* moves along the line; line stays for free */
	char *start = line; /* beginning of the command being cut */
	char separator;
	int run;

	separator = split_commands(&cursor);
	/* the first command has no separator before it: it always runs */
	if (run_command(ctx, start) == 1)
		return (1);
	while (separator != 0) /* 0: the last command has already run */
	{
		/* decide now: split_commands below overwrites the separator */
		if (separator == ';' || (separator == '&' && ctx->status == 0) ||
		(separator == '|' && ctx->status != 0))
			run = 1;
		else
			run = 0;
		start = cursor;
		separator = split_commands(&cursor);
		if (run == 1)
		{
			if (run_command(ctx, start) == 1)
				return (1);
		}
	}
	return (0);
}

/**
 * run_command - runs one command: a built-in or an external program
 * @ctx: state of the shell; ctx->word receives the words of the command
 * @command: the command to run, one of the pieces cut by split_commands
 * (ends at its separator)
 *
 * Description: the command is split into words; a built-in is run by
 * the shell itself, any other command is run by new_process. An empty
 * command is skipped. The words are freed before returning.
 * Return: 1 if the shell must stop (exit, or malloc failure), 0 otherwise
 */
int run_command(context_t *ctx, char *command)
{
	int (*func)(context_t *) = NULL;

	ctx->word = str_to_array(command);
	if (!ctx->word) /* malloc failed: stop the shell */
		return (1);
	if (ctx->word[0])
	{
		/* NULL if the command is not a built-in */
		func = find_builtin(ctx->word[0]);
		if (func)
		{
			/* 1: the built-in asks the shell to stop */
			if (func(ctx) == 1)
			{
				/* return skips the free below */
				free(ctx->word);
				return (1);
			}
		}
		else
			/* not a built-in: search the PATH and fork */
			ctx->status = new_process(ctx->word, ctx->name, ctx->count);
	}
	free(ctx->word);
	return (0);
}
