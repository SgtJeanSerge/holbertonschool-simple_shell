#include "shell.h"

/**
 * run_line - runs all the commands of a line, separated by ';'
 * @ctx: state of the shell, passed to each command
 * @line: the line read, cut in place by split_commands
 *
 * Description: the commands are run one after the other, whatever
 * their exit status; the status of the shell is the one of the last
 * command. The array of commands is freed before returning.
 * Return: 1 if the shell must stop (exit, or malloc failure), 0 otherwise
 */
int run_line(context_t *ctx, char *line)
{
	int i;
	char **cmd;

	cmd = split_commands(line);
	if (!cmd)
		return (1);
	for (i = 0; cmd[i]; i++)
	{
		if (run_command(ctx, cmd[i]) == 1)
		{
			free(cmd);
			return (1);
		}
	}
	free(cmd);
	return (0);
}

/**
 * run_command - runs one command: a built-in or an external program
 * @ctx: state of the shell; ctx->word receives the words of the command
 * @command: the command to run, one of the pieces cut by split_commands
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
