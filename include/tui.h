/// @file tui.h
/// @author Callum Smith

#ifndef TUI_H
#define TUI_H

#include <stdbool.h>
#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/ioctl.h>

// So we have two structs, a front and back, this can be thought of current frame and next frame,
// To save on writing each frame from scratch, we have a flag to know if there has been a change, and
// just update differnt pixels from back and front to back

typedef struct {
    char** matrix;
    int width;
    int height;
    bool changed;
} frame;

struct winsize* display_init();
void display_cleanup();
static void main_menu(struct winsize*);
static void commands(struct winsize*);
static void top_banner(struct winsize*);

#endif