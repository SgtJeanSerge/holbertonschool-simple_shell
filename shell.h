#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/stat.h>

extern char **environ;

char **str_to_array(char *line);
char *_getenv(const char *name);
char *find_path(char *name);
char *check_path(char *word);
int new_process(char **word, char *av, int count);
ssize_t read_line(char **line, size_t *len, int *count);

#endif
