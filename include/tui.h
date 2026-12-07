/// @file tui.h
/// @author Callum Smith

#ifndef TUI_H
#define TUI_H


#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/ioctl.h>


int display_init(); 
void display_cleanup();
static void main_menu(struct winsize*);
static void top_banner(struct winsize*);

#endif