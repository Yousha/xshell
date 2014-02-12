#ifndef MAIN_H
#define MAIN_H

// Standard C headers.
#include <stdio.h> // For I/O functions.
#include <stdlib.h> // For malloc, free, perror.
#include <string.h> // For string manipulation.
#include <ctype.h> // For character manipulation.

// Function declarations.
char **parseString(char *line);      // Tokenizes the input line into command + arguments.
void freeArgument(char **arguments); // Frees memory allocated by parseString.

/**
 * Skips leading whitespace characters in a string.
 */
unsigned int getPosition(const char *string)
{
    unsigned int i = 0;

    // Skip all whitespace until end of string or non-space character.
    while (isspace(string[i]) && string[i] != '\0')
    {
        i++;
    }

    return i;
}

/**
 * Extracts one parameter from the input string.
 * Handles quoted strings to support spaces within quotes.
 */
char *parseParameter(char *inputParameter)
{
    if (!inputParameter || strlen(inputParameter) == 0)
    {
        return NULL;
    }

    unsigned int j = 0;
    unsigned int k = strlen(inputParameter);
    char *chrParameter = malloc(MAXIMUM_ELEMENT_SIZE); // Fixed-size buffer for token.

    if (!chrParameter)
    {
        perror("malloc failed");
        return NULL;
    }

    char quote_char = '\0'; // Track quote type if inside quotes.

    // Copy characters until space or end of string (respecting quotes).
    while (j < k && inputParameter[j] != '\0' && (quote_char != '\0' || inputParameter[j] != ' '))
    {
        if (quote_char == '\0' && (inputParameter[j] == '"' || inputParameter[j] == '\''))
        {
            quote_char = inputParameter[j]; // Start of quoted string.
            j++;
            continue;
        }

        if (quote_char != '\0' && inputParameter[j] == quote_char)
        {
            j++; // End of quoted string.
            quote_char = '\0'; // Exit quote mode.
            continue;
        }

        chrParameter[j] = inputParameter[j];
        j++;
    }

    chrParameter[j] = '\0'; // Null-terminate the extracted parameter.
    return chrParameter;
}

/**
 * Tokenizes an entire command line into an array of strings.
 * Dynamically resizes argument list as needed.
 */
char **parseString(char *line)
{
    if (!line || line[0] == '\0')
    {
        return NULL;
    }

    unsigned int offset = 0;
    unsigned int capacity = 16; // Initial allocation size.
    char **chrArguments = malloc(capacity * sizeof(char *)); // Pointer to array of strings.

    if (!chrArguments)
    {
        perror("malloc failed");
        return NULL;
    }

    unsigned int j = 0;

    while (1)
    {
        offset += getPosition(line + offset); // Skip whitespace.
        line += offset;

        if (*line == '\0') // End of line.
            break;

        if (j >= capacity - 1) // If nearing capacity, double it.
        {
            capacity *= 2;
            char **newArgs = realloc(chrArguments, capacity * sizeof(char *));
            if (!newArgs)
            {
                perror("realloc failed");
                freeArgument(chrArguments);
                return NULL;
            }
            chrArguments = newArgs;
        }

        chrArguments[j] = parseParameter((char *)line); // Parse next token.
        if (!chrArguments[j])
        {
            freeArgument(chrArguments);
            return NULL;
        }

        offset = strlen(chrArguments[j]); // Move past current token.
        j++;
    }

    chrArguments[j] = NULL; // NULL-terminate the array.
    return chrArguments;
}

/**
 * Frees memory used by an array of strings.
 */
void freeArgument(char **arguments)
{
    if (!arguments)
        return;

    // Free each individual string,
    for (unsigned int j = 0; arguments[j] != NULL; j++)
    {
        free(arguments[j]);
    }

    // Free the array itself,
    free(arguments);
}

#endif // MAIN_H
