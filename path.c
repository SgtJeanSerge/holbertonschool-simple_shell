#include "shell.h"

/**
 * find_path - looks for a file in the directories of the PATH
 * @name: the name of the file to look for
 *
 * Return: the full path of the file (malloc'ed, to be freed by the caller),
 * or NULL if not found or on failure
 */
char *find_path(char *name)
{
	char *copie;
	char *dossier;
	char *concat;
	char *path;
	struct stat st;

	path = _getenv("PATH");
	if (path == NULL)
		return (NULL);
	copie = _strdup(path); /* _strtok cuts it: never cut PATH itself */
	if (copie == NULL)
		return (NULL);
	dossier = _strtok(copie, ":");

	while (dossier)
	{
		/* +2 for the '/' and the '\0' */
		concat = malloc(sizeof(char) * (_strlen(dossier) + _strlen(name) + 2));
		if (!concat)
		{
			free(copie);
			return (NULL);
		}
		_strcpy(concat, dossier);
		_strcat(concat, "/");
		_strcat(concat, name);

		if (stat(concat, &st) == 0) /* the file exists */
		{
			free(copie);
			return (concat);
		}
		free(concat);
		dossier = _strtok(NULL, ":");
	}
	free(copie);
	return (NULL);
}

/**
 * check_path - finds the full path of a command
 * @word: the command typed by the user
 *
 * Description: if the command contains a '/', it is used as is;
 * otherwise it is looked for in the directories of the PATH.
 * Return: the full path of the command (malloc'ed, to be freed by the
 * caller), or NULL if not found or on failure
 */
char *check_path(char *word)
{
	struct stat st;
	int i;

	if (!word)
		return (NULL);
	for (i = 0; word[i] != '\0'; i++)
	{
		if (word[i] == '/') /* a path: do not search the PATH */
		{
			if (stat(word, &st) == 0)
				return (_strdup(word));
			return (NULL);
		}
	}
	return (find_path(word));
}
