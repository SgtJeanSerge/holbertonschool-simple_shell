#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/stat.h>
#include <limits.h>
#include <signal.h>

/* number of bytes asked to read at once by the line reader */
#define READ_BUF_SIZE 1024

extern char **environ;

/**
 * struct context_s - state of the shell, shared with the built-ins
 * @word: NULL-terminated array of the words of the current line
 * @status: exit status of the last command run
 * @name: name of the shell (argv[0]), used in error messages
 * @count: number of the current line, used in error messages
 */
typedef struct context_s
{
	char **word;
	int status;
	char *name;
	int count;
} context_t;

/**
 * struct builtin_s - a built-in command and the function that runs it
 * @command: name of the built-in, as typed by the user
 * @func: function that runs the built-in; it receives the state of the shell
 * and returns whether the shell must stop or continue
 */
typedef struct builtin_s
{
	char *command;
	int (*func)(context_t *ctx);
} builtin_t;

char **str_to_array(char *line);
char *_getenv(const char *name);
char *find_path(char *name);
char *check_path(char *word);
int new_process(char **word, char *name, int count);
ssize_t read_line(char **line, size_t *len, int *count);
ssize_t _getline(char **line, size_t *len, int fd);
int grow_line(char **line, size_t *len);
int read_char(int fd);
int (*find_builtin(char *word))(context_t *ctx);
int exit_call(context_t *ctx);
int env_call(context_t *ctx);
size_t _strlen(const char *s);
int _strcmp(const char *s1, const char *s2);
char *_strcpy(char *dest, const char *src);
char *_strcat(char *dest, const char *src);
char *_strdup(const char *s);
int _strncmp(const char *s1, const char *s2, size_t n);
void *_memcpy(void *dest, const void *src, size_t n);
char *_strtok(char *str, const char *delim);
int is_delim(char c, const char *delim);
int _atoi(const char *s);
void handle_sigint(int sig);
int find_index(char *name);
char *build_var(char *name, char *value);
char **copy_env(void);
void free_env(char **env);
int _setenv(char *name, char *value);
int add_var(char *var);
int _unsetenv(char *name);
int setenv_call(context_t *ctx);
int unsetenv_call(context_t *ctx);
char *cd_target(context_t *ctx);
int cd_call(context_t *ctx);
char split_commands(char **cursor);
int run_command(context_t *ctx, char *command);
int run_line(context_t *ctx, char *line);

#endif
