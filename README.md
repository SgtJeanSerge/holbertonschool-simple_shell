# Simple Shell

A simple UNIX command line interpreter written in C, as part of the
Holberton School curriculum. `hsh` reads commands from the standard input,
runs them in a child process and waits for them to finish, like `/bin/sh`.

> Work in progress: this README is updated as features are added.

## Features

- Interactive mode: displays a prompt `$ ` and waits for a command
- Non-interactive mode: reads commands from a pipe or a file
- Runs commands with or without arguments (`ls -l /tmp`)
- Looks for commands in the directories of the `PATH` environment variable
- Runs commands given by a path (`/bin/ls`, `./hsh`) without searching the `PATH`
- Does not create a child process when a command cannot be found
- Ignores empty lines and lines made only of spaces or tabs
- Error messages in the same format as `sh`, using the program name (`argv[0]`)
- Handles end-of-file (`Ctrl+D`)
- Exits with the status of the last command run, like `sh`
- Built-in commands `exit` and `env`

## Requirements

- Ubuntu 20.04 LTS
- gcc with the options `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Code written in the Betty style

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive mode

```
$ ./hsh
$ ls
hsh main.c shell.c
$ /bin/ls -l shell.c
-rw-r--r-- 1 user user 1024 Dec 24 10:00 shell.c
$ ^D
```

### Non-interactive mode

```
$ echo "/bin/ls" | ./hsh
hsh main.c shell.c test_ls_2
$ cat test_ls_2
/bin/ls
/bin/ls
$ cat test_ls_2 | ./hsh
hsh main.c shell.c test_ls_2
hsh main.c shell.c test_ls_2
```

### Commands and the PATH

A command that contains a `/` is used as a path, relative or absolute, and
runs only if that file exists. Any other command is looked for in each
directory of the `PATH`, in order:

```
$ echo "ls" | ./hsh
hsh main.c shell.c
$ echo "/bin/ls" | env -i ./hsh
hsh main.c shell.c
$ echo "ls" | env -i ./hsh
./hsh: 1: ls: not found
```

### Built-in commands

A built-in is a command run by the shell itself, without creating a child
process and without searching the `PATH`.

| Built-in | Description |
| --- | --- |
| `exit` | Exits the shell with the status of the last command run (arguments are not handled) |
| `env` | Prints the current environment, one `NAME=value` variable per line |

```
$ echo "exit" | ./hsh; echo $?
0
$ printf "qwerty\nexit\nls\n" | ./hsh; echo $?
./hsh: 1: qwerty: not found
127
```

The commands after `exit` are not run.

```
$ echo "env" | env -i USER=julien PATH=/bin ./hsh
USER=julien
PATH=/bin
```

### Errors

When a command cannot be found, `hsh` prints an error on the standard error,
with its own name, the line number and the command:

```
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

### Exit status

`hsh` exits with the status of the last command it ran. Empty lines do not
change it, and it is `0` if no command was run. A command that cannot be
found gives the status `127`:

```
$ echo "qwerty" | ./hsh; echo $?
./hsh: 1: qwerty: not found
127
$ echo "ls /nonexistent" | ./hsh; echo $?
ls: cannot access '/nonexistent': No such file or directory
2
```

## Manual

```bash
man ./man_1_simple_shell
```

## Author

See the [AUTHORS](AUTHORS) file.
