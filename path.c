#include "shell.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/**
 * build_path - Builds a full command path.
 * @dir: PATH directory.
 * @command: Command name.
 *
 * Return: Full path or NULL.
 */
char *build_path(char *dir, char *command)
{
	char *full_path;
	size_t len;

	len = strlen(dir) + strlen(command) + 2;
	full_path = malloc(len);
	if (full_path == NULL)
		return (NULL);

	strcpy(full_path, dir);
	strcat(full_path, "/");
	strcat(full_path, command);

	if (access(full_path, X_OK) == 0)
		return (full_path);

	free(full_path);
	return (NULL);
}

/**
 * find_command - Finds a command in PATH.
 * @command: Command to search for.
 *
 * Return: Full path or NULL.
 */
char *find_command(char *command)
{
	char **env;
	char *path, *path_copy, *dir, *full_path;

	if (command == NULL || command[0] == '\0')
		return (NULL);

	if (strchr(command, '/') != NULL)
	{
		if (access(command, X_OK) == 0)
			return (strdup(command));
		return (NULL);
	}

	path = NULL;
	for (env = environ; *env != NULL; env++)
	{
		if (strncmp(*env, "PATH=", 5) == 0)
		{
			path = *env + 5;
			break;
		}
	}

	if (path == NULL)
		return (NULL);

	path_copy = strdup(path);
	if (path_copy == NULL)
		return (NULL);

	dir = strtok(path_copy, ":");
	while (dir != NULL)
	{
		full_path = build_path(dir, command);
		if (full_path != NULL)
		{
			free(path_copy);
			return (full_path);
		}
		dir = strtok(NULL, ":");
	}

	free(path_copy);
	return (NULL);
}
