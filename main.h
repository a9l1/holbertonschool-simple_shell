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
void execute_command(char **args);
char **parse_line(char *line);
#endif /* MAIN_H */
