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
- Reads its input by blocks with its own `_getline`, for lines of any length
- Ignores empty lines and lines made only of spaces or tabs
- Runs several commands on one line, separated by `;`
- Handles the logical operators `&&` and `||`
- Error messages in the same format as `sh`, using the program name (`argv[0]`)
- Handles end-of-file (`Ctrl+D`)
- Does not quit on `Ctrl+C`: displays a new prompt instead
- Exits with the status of the last command run, like `sh`, or with the one
  given to `exit`
- Built-in commands `exit`, `env`, `setenv`, `unsetenv` and `cd`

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

### Ctrl+C

`Ctrl+C` makes the terminal send the signal `SIGINT`, which kills a program by
default. In interactive mode, `hsh` uses `signal` to call its own function
instead: the line being typed is dropped and a new prompt is displayed. A
command run by `hsh` still stops on `Ctrl+C`, because `execve` gives it back
the default action.

```
$ ./hsh
$ ^C
$ ^C
$ ls /var
backups  cache  lib  local  log  mail  opt  run  spool  tmp
$ ^C
$ exit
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

### Reading the input

`hsh` does not use `getline`. Its own version, `_getline`, asks `read` for up
to 1024 bytes at once (`READ_BUF_SIZE` in `shell.h`) and keeps them in a static
buffer, then gives the lines one by one. `read` is called again only when the
buffer is used up. A line longer than its allocated memory makes that memory
double, and a last line without a newline is run like the others:

```
$ printf "echo one\necho two" | ./hsh
one
two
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

### Command separator

The commands of a line separated by `;` are run one after the other, from
left to right, whether the previous one succeeded or not. Spaces around `;`
are optional. The exit status is the one of the last command run:

```
$ echo "ls /hbtn ; ls /var" | ./hsh; echo $?
ls: cannot access '/hbtn': No such file or directory
backups  cache  lib  local  log  mail  opt  run  spool  tmp
0
$ echo "ls /var;ls /hbtn" | ./hsh; echo $?
backups  cache  lib  local  log  mail  opt  run  spool  tmp
ls: cannot access '/hbtn': No such file or directory
2
```

Empty commands, such as the one after a final `;`, are ignored.

### Logical operators

`&&` and `||` run the next command only under a condition on the exit
status of the last command run:

| Separator | The next command runs... |
| --- | --- |
| `;` | always |
| `&&` | only if the last command run succeeded (status `0`) |
| `\|\|` | only if the last command run failed (status other than `0`) |

```
$ echo "ls /var && ls /var" | ./hsh
backups  cache  lib  local  log  mail  opt  run  spool  tmp
backups  cache  lib  local  log  mail  opt  run  spool  tmp
$ echo "ls /hbtn && ls /var" | ./hsh
ls: cannot access '/hbtn': No such file or directory
$ echo "ls /var || ls /var" | ./hsh
backups  cache  lib  local  log  mail  opt  run  spool  tmp
$ echo "ls /hbtn || ls /var" | ./hsh
ls: cannot access '/hbtn': No such file or directory
backups  cache  lib  local  log  mail  opt  run  spool  tmp
```

The separators are read from left to right, and each one looks at the
status of the last command that was actually run: a command that is
skipped does not change it. So `||` can catch a failure earlier in the
chain, and `;` runs the next command whatever happened before:

```
$ echo "ls /hbtn && ls /var || echo caught ; echo end" | ./hsh
ls: cannot access '/hbtn': No such file or directory
caught
end
```

The line is cut one command at a time, on `;`, `&&` or `||`, with or
without spaces around them; each command is then cut into words. A single
`&` or `|` is not a separator.

### Built-in commands

A built-in is a command run by the shell itself, without creating a child
process and without searching the `PATH`.

| Built-in | Description |
| --- | --- |
| `exit [status]` | Exits the shell with `status`, or with the status of the last command run if it is not given |
| `env` | Prints the current environment, one `NAME=value` variable per line |
| `setenv VARIABLE VALUE` | Creates the variable `VARIABLE` with the value `VALUE`, or changes its value if it exists |
| `unsetenv VARIABLE` | Removes the variable `VARIABLE` (nothing happens if it does not exist) |
| `cd [DIRECTORY]` | Changes the current directory to `DIRECTORY`, to `$HOME` without an argument, or to the previous directory with `-` |

```
$ echo "exit" | ./hsh; echo $?
0
$ printf "qwerty\nexit\nls\n" | ./hsh; echo $?
./hsh: 1: qwerty: not found
127
```

`status` must be a positive integer or `0`. The system keeps only its last 8
bits, so `exit 300` gives `44`. If it is not a valid number, `hsh` prints an
error and exits with the status `2`. Any other argument is ignored.

```
$ echo "exit 98" | ./hsh; echo $?
98
$ echo "exit abc" | ./hsh; echo $?
./hsh: 1: exit: Illegal number: abc
2
```

The commands after `exit` are not run, on the same line or the next ones:

```
$ echo "echo one ; exit 3 ; echo two" | ./hsh; echo $?
one
3
```

```
$ echo "env" | env -i USER=julien PATH=/bin ./hsh
USER=julien
PATH=/bin
```

At start-up, `hsh` makes its own copy of the environment, allocated with
`malloc`, so that `setenv` and `unsetenv` can change it. The changes are
seen by the next built-ins and passed to the commands run by `hsh`:

```
$ printf "setenv GREETING hello
unsetenv USER
env
" | env -i USER=julien PATH=/bin ./hsh
PATH=/bin
GREETING=hello
```

On failure, `setenv` and `unsetenv` print an error on the standard error and
set the status to `2`: wrong number of arguments, or for `setenv`, a name
that is empty or contains a `=`:

```
$ echo "setenv GREETING" | ./hsh
./hsh: 1: setenv: usage: setenv VARIABLE VALUE
$ echo "setenv A=B 1" | ./hsh
./hsh: 1: setenv: cannot set A=B
```

`cd` must be a built-in: a child process cannot change the directory of
its parent. After each change, `OLDPWD` holds the previous directory and
`PWD` the new one, as an absolute path. `cd -` goes back to `OLDPWD` and
prints the new directory:

```
$ printf "cd /tmp\ncd /usr\ncd -\npwd\n" | ./hsh
/tmp
/tmp
```

Like `sh`, `cd` stays in the current directory without an error when `HOME`
(or `OLDPWD` for `cd -`) is not set. If the directory cannot be changed, it
prints an error and sets the status to `2`:

```
$ echo "cd /nope" | ./hsh
./hsh: 1: cd: can't cd to /nope
```

### Errors

When a command cannot be found, `hsh` prints an error on the standard error,
with its own name, the line number and the command:

```
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

### Exit status

`hsh` exits with the status given to `exit`, or else with the status of the
last command it ran. Empty lines do not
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
