
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#include "input.h"
#include "ui.h"

void readLine(const char *prompt, char *buffer, size_t size)
{
    size_t length;

    if (size == 0)
        return;

    uiPrint(UI_COLOR_BLUE, "%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        if (feof(stdin)) {
            printf("\nInput stream closed. Exiting.\n");
            exit(EXIT_SUCCESS);
        }
        return;
    }

    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
    else {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Clear the remaining input */
        }
    }
}

int readInt(const char *prompt)
{
    char buffer[100];
    char *end;
    long value;

    while (1) {

        readLine(prompt, buffer, sizeof(buffer));

        errno = 0;
        value = strtol(buffer, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (buffer[0] != '\0' &&
            *end == '\0' &&
            errno != ERANGE &&
            value >= INT_MIN &&
            value <= INT_MAX) {

            return (int)value;
        }

        uiPrint(UI_COLOR_RED, "Invalid input! Please enter a valid number.\n");
    }
}
