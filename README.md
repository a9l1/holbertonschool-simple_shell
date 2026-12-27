# Simple Shell

## Description

Simple Shell is a command-line interpreter written in C as part of the Holberton School curriculum.

The project aims to recreate a simplified version of the Unix shell, allowing users to execute commands and interact with the operating system.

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

Run commands through the shell in non-interactive mode:

```bash
echo "/bin/ls" | ./hsh
```

## Features

The project is designed to support:

- Interactive mode.
- Non-interactive mode.
- Command execution.
- PATH handling.
- Built-in commands.

The implemented features will be documented as development progresses.

## Requirements

- Ubuntu 20.04 LTS
- GCC compiler
- C programming language
- Betty coding style

## Authors

See the AUTHORS file for contributors.
