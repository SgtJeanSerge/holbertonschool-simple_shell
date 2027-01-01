#include "shell.h"

/**
 * cd_target - finds the directory that cd must go to
 * @ctx: state of the shell; ctx->word[1] is the argument of cd, if any
 *
 * Description: without an argument, the target is the value of HOME;
 * with "-", it is the value of OLDPWD; otherwise it is the argument
 * itself. The string returned by _getenv points inside environ: it is
 * not a copy, and it is freed if the variable is changed by _setenv.
 * Return: the target directory, or NULL if the variable needed is not set
 */
char *cd_target(context_t *ctx)
{
	if (!ctx->word[1])
		return (_getenv("HOME"));
	if (_strcmp(ctx->word[1], "-") == 0)
		return (_getenv("OLDPWD"));
	return (ctx->word[1]);
}

/**
 * cd_call - runs the cd built-in: "cd [DIRECTORY]"
 * @ctx: state of the shell, whose status is set to 0, or 2 on failure
 *
 * Description: changes the current directory of the shell, then updates
 * OLDPWD (the directory before) and PWD (the directory after).
 * "cd -" prints the new directory. If the directory cannot be changed,
 * an error message is printed on stderr and nothing is updated.
 * Return: 0, so that main continues
 */
int cd_call(context_t *ctx)
{
	char prevdir[PATH_MAX];
	char newdir[PATH_MAX];
	char *destdir;

	getcwd(prevdir, PATH_MAX);
	destdir = cd_target(ctx);
	if (!destdir)
	{
		destdir = ".";
	}
	if (chdir(destdir) == -1)
	{
		fprintf(stderr, "%s: %d: %s: can't cd to %s\n",
ctx->name, ctx->count, ctx->word[0], destdir);
		ctx->status = 2;
		return (0);
	}
	getcwd(newdir, PATH_MAX);
	if (_setenv("OLDPWD", prevdir) == -1 || _setenv("PWD", newdir) == -1)
	{
		ctx->status = 2;
		return (0);
	}
	if (ctx->word[1] && _strcmp(ctx->word[1], "-") == 0)
	{
		printf("%s\n", newdir);
		fflush(stdout);
	}
	ctx->status = 0;
	return (0);
}
