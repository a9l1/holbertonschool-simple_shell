# Simple Shell

## Description

Simple Shell is a command-line interpreter written in C as part of the Holberton School curriculum.

The project recreates a simplified Unix shell that allows users to execute commands and interact with the operating system.

## Installation

Clone the repository:

```bash
git clone https://github.com/a9l1/holbertonschool-simple_shell.git
cd holbertonschool-simple_shell
```

## Compilation

Compile the project using:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Run the shell in interactive mode:

```bash
./hsh
```

Run a command using its full path:

```bash
/bin/ls
```

Run a command using its name:

```bash
ls
```

Run commands in non-interactive mode:

```bash
echo "/bin/ls" | ./hsh
```

## Features

Currently implemented:

- Interactive mode with a command prompt.
- Non-interactive input support.
- Command-line parsing into arguments.
- Process creation using `fork()`.
- Command execution using `execve()`.
- Searching for commands through the `PATH` environment variable.
- Execution using full command paths.
- Error handling for commands that cannot be found.
- Waiting for child processes using `waitpid()`.

## Requirements

- Ubuntu 20.04 LTS
- GCC compiler
- C programming language
- Betty coding style

## Authors
Rogaiah	Alnemari
Abdulelah Aljubiri
