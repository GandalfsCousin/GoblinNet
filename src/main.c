/// @file main.c
/// @author Alexander Wallace
/// Command file for Goblin Net. A custom encrypted p2p connection service

// Standard Linux Libs
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <ctype.h>
#include <pthread.h>
#include <fcntl.h>
#include <semaphore.h>
#include <signal.h>
#include <ifaddrs.h>
#include <stdbool.h>
#include <poll.h>
#include <errno.h>

// Goblin net imports
#include "error.h"
#include "tui.h"
#include "host.h"
#include "join.h"

volatile sig_atomic_t resized = 0;


// Prototypes 
//* Tmp, will move to other files later most likely, need a slim main
char* parse_cli(int argc, char** argv);
void handle_resize(int sig);


int main(int argc, char** argv)
{
    // Set up, getting frams in order 
    char* userName = parse_cli(argc, argv);
    struct winsize* window = display_init();

    if (window == NULL) {
        display_cleanup();
        return EXIT_FAILURE;
    }

    struct sigaction sa = {0};
    sa.sa_handler = handle_resize;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGWINCH, &sa, NULL);

    frame front = {.width = window->ws_col, .height = window->ws_row, .changed = false};
    front.matrix = malloc(front.height * sizeof(cell*));
    for (int i = 0; i < front.height; i++) {
        front.matrix[i] = malloc(front.width * sizeof(cell));
        for (int j = 0; j < front.width; j++) {
            front.matrix[i][j] = default_cell();
        }
    }
    frame back = {.width = window->ws_col, .height = window->ws_row, .changed = false};
    back.matrix = malloc(back.height * sizeof(cell*));
    for (int i = 0; i < back.height; i++) {
        back.matrix[i] = malloc(back.width * sizeof(cell));
        for (int j = 0; j < back.width; j++) {
            back.matrix[i][j]  = default_cell();
        }
    }

    // Setting up poll to get char inputs read
    struct pollfd pfd;
    pfd.fd = STDIN_FILENO;
    pfd.events = POLLIN;

    char buffer[256];

    render_screen(SCREEN_MAIN_MENU, &back);

    while (true) {
        int ret = poll(&pfd, 1, 12);

        // Some error signal, can use this for resizing too
        if (ret == -1) {
            if (errno == EINTR) continue; // Interrupted by signal, retry
            // Means control D works to exit safe
            break;
        }

        // Poll returns valid information
        if (ret > 0 && (pfd.revents & POLLIN)) {
            // input so command in

            ssize_t bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer) - 1);

            if (bytes_read > 0) {
                // Okay, this is where to actually use the command, will do it like BTOP
                // where you have single letters to do certain tasks

                buffer[bytes_read] = '\0';

                // due to update multiple letters can come in at once, just take first
                if (strncmp(buffer, "q", 1) == 0) {
                    break;
                } else if (strncmp(buffer, "h", 1) == 0) {
                    // Host Command
                    host_establish_chat(userName, &front, &back);
                    render_screen(SCREEN_MAIN_MENU, &back); // force back into main mode
                } else if (strncmp(buffer, "j", 1) == 0) {
                    join_establish_chat(userName, &front, &back);
                    render_screen(SCREEN_MAIN_MENU, &back); // force back into main mode
                } else if (strncmp(buffer, "v", 1) == 0) {
                    break;
                } else if (strncmp(buffer, "t", 1) == 0) {
                    change_theme(&back);
                }
                

            } else {
                break;
            }

        } 

        // Update the tui
        update_display(&front, &back);

        // check for resize
        if (resized) {
            resized = 0;

            struct winsize ws;

            if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {

                resize_frame(&back, ws.ws_col, ws.ws_row);
                resize_frame(&front, ws.ws_col, ws.ws_row);

                clear_frame(&back);
                update_display(&front, &back);

                render_screen(SCREEN_MAIN_MENU, &back);
                update_display(&front, &back);
            }
        }
    }

    display_cleanup();
    return EXIT_OK;
}


/**
 * Given CLI args check validity and creates UserInfo
 * ? "goblinnet [--name <name>]"
 * @param argc number of arguments in command line
 * @param argv vector of string pointers for command arguments
 * @returns updated UserInfo with name if given
 */
char* parse_cli(int argc, char** argv)
{
    int MINAGRS = 1;
    int MAXARGS = 3;
    if (argc < MINAGRS || argc > MAXARGS){
        // Too many or too few
        exit_usage_error();
    }

    char* userName = "User";

    if (argc != 1) {
        if (strcmp("--name", argv[1]) == 0 && argc == 3) {
            userName = argv[2];
        } else {
            // gibberish command
            exit_usage_error();
        }
    }

    return userName;
}


void handle_resize(int sig)
{
    (void)sig;
    resized = 1;
}