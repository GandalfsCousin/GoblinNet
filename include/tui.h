/// @file tui.h
/// @author Alexander Wallace, Callum Smith

#ifndef TUI_H
#define TUI_H

#include <stdbool.h>
#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <string.h>
#include <stdlib.h>
#include "theme.h"
#include "textchat.h"
#include <signal.h>

extern volatile sig_atomic_t resized;

typedef enum {
    SCREEN_MAIN_MENU,
    SCREEN_HOST,
    SCREEN_JOIN,
    SCREEN_CHAT
} Screen;

// So we have two structs, a front and back, this can be thought of current frame and next frame,
// To save on writing each frame from scratch, we have a flag to know if there has been a change, and
// just update differnt pixels from back and front to back

typedef struct {
    char    c;
    char*   fg;
    char*   bg;
    bool    bold;
    bool    italic;
    bool    underline;
} cell;

typedef struct {
    cell**  matrix;
    int     width;
    int     height;
    bool    changed;
} frame;

typedef struct {
    char**  colours;
    int     nColours;
    int     curColourI;
    char*   curColour;
} pallet;

struct winsize* display_init();
void display_cleanup();
void update_display(frame*, frame*);
void resize_frame(frame*, int, int);
bool cellcmp(cell*, cell*);
bool cmdscmp(cell*, cell*);
cell default_cell();
void format(cell*);
void change_theme(frame*);
void clear_frame(frame*);
void render_screen(Screen, frame*);
void load_top_banner(frame*);
void load_commands(frame*);
void load_boarder(frame*);
void load_theme_name(frame*);
void load_chat_border(frame*);
void load_chat_commands(frame*);
void load_main_chatbox(frame*, TextBox*);
void render_input_box(frame*, char*, int, int, int, bool);

#endif