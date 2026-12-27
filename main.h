
#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <string.h>

extern char **environ;

int main(int argc, char **argv);
int execute_command(char **args, char *name, unsigned long line_number);
char **parse_line(char *line);
char *find_command(char *command);

#endif /* MAIN_H */

