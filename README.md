xShell - An simple/basic GNU+Linux shell.
(moved from old Gitorious.org server to here)

Description:
---------------
xShell is a basic command-line shell written in C for GNU+Linux OS. It supports running external commands, handles user input, and includes built-in 'exit' functionality. This shell demonstrates process forking, execution, and simple input parsing.

Requirements:
---------------
- GNU+Linux OS
- GCC compiler
- Make tool

Usage:
---------------
To compile using Makefile:
    make

To compile manually:
    gcc main.c -o xshell -std=c99 -Wall -Wextra -g

To run the shell:
    ./xshell

Then type commands at prompt:
    [xShell]: ls -l
    [xShell]: echo "Hello, world!"
    [xShell]: exit

Notes:
---------------
- This shell does not support pipes, redirection, background jobs, or environment variables.

