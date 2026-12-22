#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "shell.h"

/**
 * execute_command - Executes a command in a child process.
 * @command: Command to execute.
 * @name: Name of the shell program.
 *
 * Return: Exit status of the command.
 */
int execute_command(char *command, char *name)
{
	pid_t pid;
	int status;
	char *args[2];

	args[0] = command;
	args[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(command, args, environ);
		perror(name);
		_exit(127);
	}
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

/**
 * main - Entry point of the simple shell.
 * @argc: Number of arguments.
 * @argv: Array of arguments.
 *
 * Return: Exit status of the last command.
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char *command;
	size_t len = 0;
	ssize_t nread;
	int status = 0;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		command = strtok(line, " \t\r\n");
		if (command == NULL)
			continue;

		status = execute_command(command, argv[0]);
	}

	free(line);
	return (status);
}
