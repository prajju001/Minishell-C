#ifndef MAIN_H
#define MAIN_H

//header files
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>
#include <termios.h>
#include <unistd.h>
 
// Constants to represent different command types
#define BUILTIN		1
#define EXTERNAL	2
#define NO_COMMAND  3

//list of built-in commands

char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", "jobs", "fg", "bg", NULL};

char* externals[153] = {NULL};

typedef struct process{		// Structure to represent a stopped background process, containing its command string, process ID, and a pointer to the next process in the linked list
	char cmd[30];
	pid_t pid;
	struct process* link;
}proc_list;

void scan_input(char *prompt, char *input_string);
int check_command_type(char *command);
void insert_info(int pid, char* input_string, proc_list** head);
void execute_internal_commands(char **input_cmds, int cmd_cnt, char* input_string);
void execute_external_commands(char **input_cmds, int cmd_cnt);
void signal_handlr(int signum);
void extract_external_commands(char **external_commands);

#endif


