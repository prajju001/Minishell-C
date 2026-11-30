# Minishell — A Simple Unix Shell in C

A command-line shell implemented in C that replicates fundamental functionalities of a Unix/Linux shell. This project explores Linux system programming concepts such as process creation, inter-process communication, signal handling, command execution, and job management.

## Overview

Minishell is a custom shell application that accepts user commands, identifies built-in and external commands, executes processes, and manages their execution.

The objective of this project is to understand how a Unix/Linux shell works internally and how operating-system interfaces are used to implement one.

## Features

### 1. Command Prompt
- Customizable shell prompt using `PS1`.
- Reads and processes user commands interactively.

### 2. Built-in Commands

Implemented shell commands include:

| Command | Description |
|---|---|
| `cd` | Change the current working directory |
| `pwd` | Display the current working directory |
| `echo` | Display text and supported shell variables |
| `exit` | Terminate the shell |
| `jobs` | Display tracked background/stopped jobs |
| `fg` | Bring a job to the foreground |
| `bg` | Resume a job in the background |

Supported special variables include:

- `$SHELL` – Shell-related environment information.
- `$$` – Shell process ID.
- `$?` – Exit status of the previous command.

### 3. External Command Execution
- Identifies external commands separately from built-in commands.
- Uses an external command list (`external_cmd.txt`) for command classification.
- Creates child processes using `fork()`.
- Executes external programs using `execvp()`.

### 4. Pipeline Implementation

Supports command pipelines using the pipe (`|`) operator.

Example:

```bash
ls | wc -l
```

Linux system calls and interfaces used:

- `pipe()` – Creates a communication channel between processes.
- `fork()` – Creates child processes.
- `dup2()` – Redirects standard input/output.
- `execvp()` – Executes external commands.

### 5. Signal Handling

Handles terminal signals, including:

- `SIGINT` – Interrupt handling using Ctrl+C.
- `SIGTSTP` – Suspend handling using Ctrl+Z.
- Signal disposition management between parent and child processes.

### 6. Job Management

Implements foreground and background process management.

- Tracks child processes.
- Uses `waitpid()` to monitor process states.
- Maintains job information using a linked list.
- Supports process continuation using `SIGCONT`.

## Technologies and Concepts

| Category | Technologies |
|---|---|
| Programming Language | C |
| Operating System | Linux |
| Compiler | GCC |
| Process Management | `fork()`, `execvp()`, `waitpid()` |
| IPC | Pipes |
| File Descriptor Management | `dup2()`, `close()` |
| Signals | `signal()`, `sigaction()`, `SIGINT`, `SIGTSTP` |
| Data Structures | Linked Lists |
| String Processing | `strtok()`, string manipulation |

## Project Structure

```text
minishell/
├── main.c
├── MAIN_H.h
├── external_cmd.txt
├── README.md
└── .gitignore
```

## Compilation and Execution

### 1. Clone the repository

```bash
git clone https://github.com/prajju001/Minishell-C
cd https://github.com/prajju001/Minishell-C
```

### 2. Compile the source code

```bash
gcc -Wall -Wextra -g main.c -o minishell
```

### 3. Run Minishell

```bash
./minishell
```

**Note:** Keep `external_cmd.txt` in the project directory because the shell uses this file for external command classification.

## Example Usage

```bash
minishell$ pwd
/home/user

minishell$ echo Hello World
Hello World

minishell$ ls | wc -l
12

minishell$ cd /tmp

minishell$ pwd
/tmp

minishell$ exit
```

*Example commands and output are illustrative.*

## Learning Outcomes

Through this project, I explored:

- Internal working of Unix/Linux shells.
- Parent-child process relationships.
- Process creation and program execution.
- Inter-process communication using pipes.
- File descriptor duplication and redirection.
- Signal handling and process termination.
- Foreground and background process management.
- Exit status and child-process monitoring.
- Linked-list-based process tracking.

## Future Improvements

- Improved command parsing and tokenization.
- Support for quoted strings and escape sequences.
- Input/output redirection.
- Enhanced job control and terminal handling.
- More robust signal handling.
- Improved error handling and memory management.

## Author

**Prajwal**

Electronics and Communication Engineer | C Programming | Linux System Programming

---

*This project was developed to explore Linux system programming and understand Unix shell internals.*