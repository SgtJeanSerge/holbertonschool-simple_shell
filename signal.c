#include "shell.h"

/**
 * handle_sigint - runs when the user types Ctrl+C (signal SIGINT)
 * @sig: number of the signal received (unused: only SIGINT is handled)
 *
 * Description: called by the system, not by the shell. Replacing the
 * default action (which kills the program) keeps the shell running;
 * a new line and a new prompt are printed with write, which has no
 * buffer and is safe to call while another output is in progress.
 */
void handle_sigint(int sig __attribute__((unused)))
{
	write(STDOUT_FILENO, "\n$ ", 3);
}
