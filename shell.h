#ifndef SHELL_H
#define SHELL_H

extern char **environ;

char *find_command(char *command);
char *build_path(char *dir, char *command);

#endif
