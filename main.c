#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "shell.h"

/**
 * print_environment - Prints the current environment.
 */
void print_environment(void)
{
	char **env;

	for (env = environ; *env != NULL; env++)
		printf("%s\n", *env);
}

/**
 * execute_command - Executes a command in a child process.
 * @args: Array of command arguments.
 * @name: Name of the shell program.
 *
 * Return: Exit status of the command.
 */
int execute_command(char **args, char *name)
{
	pid_t pid;
	int status;
	char *command;

	command = find_command(args[0]);
	if (command == NULL)
	{
		fprintf(stderr, "%s: 1: %s: not found\n", name, args[0]);
		return (127);
	}

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(command);
		return (1);
	}
	if (pid == 0)
	{
		execve(command, args, environ);
		perror(name);
		_exit(127);
	}
	free(command);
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
 * parse_command - Splits a command into arguments.
 * @line: Input command line.
 *
 * Return: Array of arguments or NULL on failure.
 */
char **parse_command(char *line)
{
	char **args;
	char *token;
	size_t i = 0;

	args = malloc((strlen(line) + 1) * sizeof(char *));
	if (args == NULL)
		return (NULL);

	token = strtok(line, " \t\r\n");
	while (token != NULL)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, " \t\r\n");
	}
	args[i] = NULL;
	return (args);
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
	char **args;
	size_t len = 0;
	int status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		if (getline(&line, &len, stdin) == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		args = parse_command(line);
		if (args == NULL)
		{
			free(line);
			return (1);
		}
		if (args[0] != NULL && strcmp(args[0], "exit") == 0)
		{
			free(args);
			free(line);
			return (status);
		}
		if (args[0] != NULL && strcmp(args[0], "env") == 0)
			print_environment();
		else if (args[0] != NULL)
			status = execute_command(args, argv[0]);
		free(args);
	}
	free(line);
	return (status);
}
