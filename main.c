/*
* Name: xShell
* Description: An simple/basic Linux shell.
* Version: 1.0.0 build 1
* Platform: Unix/Linux
* Compiler: Gnu C Compiler(GCC)
* Language: English
* Developer: Yousha Aleayoub
* License: BSD
* Contact: yousha.a@hotmail.com
* Link: http://yousha.blog.ir/
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "main.h"

#define MAX_INPUT_LENGTH 1024

int main(void)
{
    char input[MAX_INPUT_LENGTH];
    char **commands = NULL;
    pid_t pid;
    int status;

    while (1)
    {
        printf("[xShell]: ");
        fflush(stdout);
        if (fgets(input, MAX_INPUT_LENGTH, stdin) == NULL)
        {
            // Handle EOF (Ctrl+D).
            printf("\n");
            break;
        }
        // Remove trailing newline.
        input[strcspn(input, "\n")] = '\0';
        // Skip empty or whitespace-only input.
        if (input[0] == '\0' || getPosition(input) >= strlen(input))
        {
            continue;
        }
        commands = parseString(input);
        if (commands == NULL || commands[0] == NULL)
        {
            fprintf(stderr, "Failed to parse command.\n");
            continue;
        }
        // Handle built-in exit command.
        if (strcmp("exit", commands[0]) == 0)
        {
            freeArgument(commands);
            break;
        }
        pid = fork();
        if (pid < 0)
        {
            perror("fork failed");
            freeArgument(commands);
            continue;
        }
        if (pid == 0)
        {
            // Child process.
            execvp(commands[0], commands);
            perror("execvp failed");
            freeArgument(commands);
            exit(EXIT_FAILURE);
        }
        else
        {
            // Parent process.
            waitpid(pid, &status, 0);
            freeArgument(commands);
        }
    }

    return 0;
}
