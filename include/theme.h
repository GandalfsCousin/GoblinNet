/// @file tui.h
/// @author Alexander Wallace, Callum Smith

#ifndef THEME_H
#define THEME_H

#include <stdbool.h>
#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <string.h>
#include <stdlib.h>


// default fg Colours
#define ANSI_BLACK      "\033[30m"
#define ANSI_RED        "\033[31m"
#define ANSI_GREEN      "\033[32m"
#define ANSI_YELLOW     "\033[33m"
#define ANSI_BLUE       "\033[34m"
#define ANSI_MAGENTA    "\033[35m"
#define ANSI_CYAN       "\033[36m"
#define ANSI_WHITE      "\033[37m"
#define ANSI_RESET      "\033[0m"
#define ANSI_BOLD       "\033[1m"

typedef struct {
    char* background;
    char* banner;
    char* text;
    char* border;
    char* name;
} Theme;

typedef struct {
    Theme* themeList;
    int numThemes;
    Theme curTheme;
    int curThemeIndex;
} ThemeSettings;

extern ThemeSettings THEMES;
#endif