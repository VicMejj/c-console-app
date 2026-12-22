#include <stdarg.h>
#include <stdio.h>

#include "ui.h"

#ifdef _WIN32
#include <windows.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

static HANDLE outputHandle = INVALID_HANDLE_VALUE;
static WORD originalAttributes = 0;
static int useAnsiColors = 0;
static int useWindowsColors = 0;

static WORD windowsColor(UiColor color)
{
    switch (color) {
        case UI_COLOR_CYAN: return FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        case UI_COLOR_GREEN: return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        case UI_COLOR_YELLOW: return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        case UI_COLOR_RED: return FOREGROUND_RED | FOREGROUND_INTENSITY;
        case UI_COLOR_BLUE: return FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        case UI_COLOR_MAGENTA: return FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        case UI_COLOR_DEFAULT: default: return originalAttributes;
    }
}

void uiInit(void)
{
    DWORD mode;
    CONSOLE_SCREEN_BUFFER_INFO info;
    outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    if (outputHandle == NULL || outputHandle == INVALID_HANDLE_VALUE ||
        !GetConsoleMode(outputHandle, &mode) ||
        !GetConsoleScreenBufferInfo(outputHandle, &info))
        return;

    originalAttributes = info.wAttributes;
    if (SetConsoleMode(outputHandle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
        useAnsiColors = 1;
    else
        useWindowsColors = 1;
}

#else
#include <unistd.h>

static int useAnsiColors = 0;

void uiInit(void)
{
    useAnsiColors = isatty(STDOUT_FILENO) != 0;
}
#endif

static const char *ansiColor(UiColor color)
{
    switch (color) {
        case UI_COLOR_CYAN: return "\x1b[96m";
        case UI_COLOR_GREEN: return "\x1b[92m";
        case UI_COLOR_YELLOW: return "\x1b[93m";
        case UI_COLOR_RED: return "\x1b[91m";
        case UI_COLOR_BLUE: return "\x1b[94m";
        case UI_COLOR_MAGENTA: return "\x1b[95m";
        case UI_COLOR_DEFAULT: default: return "\x1b[0m";
    }
}

void uiPrint(UiColor color, const char *format, ...)
{
    va_list arguments;

#ifdef _WIN32
    int colored = useAnsiColors || useWindowsColors;
    if (useAnsiColors)
        fputs(ansiColor(color), stdout);
    else if (useWindowsColors)
        SetConsoleTextAttribute(outputHandle, windowsColor(color));
#else
    int colored = useAnsiColors;
    if (useAnsiColors)
        fputs(ansiColor(color), stdout);
#endif

    va_start(arguments, format);
    vprintf(format, arguments);
    va_end(arguments);

#ifdef _WIN32
    if (useAnsiColors)
        fputs(ansiColor(UI_COLOR_DEFAULT), stdout);
    else if (useWindowsColors)
        SetConsoleTextAttribute(outputHandle, originalAttributes);
#else
    if (useAnsiColors)
        fputs(ansiColor(UI_COLOR_DEFAULT), stdout);
#endif

    (void)colored;
}
