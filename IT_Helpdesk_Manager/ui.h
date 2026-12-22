#ifndef UI_H
#define UI_H

typedef enum {
    UI_COLOR_DEFAULT,
    UI_COLOR_CYAN,
    UI_COLOR_GREEN,
    UI_COLOR_YELLOW,
    UI_COLOR_RED,
    UI_COLOR_BLUE,
    UI_COLOR_MAGENTA
} UiColor;

void uiInit(void);
void uiPrint(UiColor color, const char *format, ...);

#endif
