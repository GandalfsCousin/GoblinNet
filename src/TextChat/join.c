#include "host.h"

// Entry point from main, creates the network backend putting it in struct
void join_establish_chat(char* name, frame* front, frame* back)
{
    render_screen(SCREEN_JOIN, back);


    // Join here
    int fd = connect_to_server("localhost", "8877");

    dprintf(fd, "penis");
    
}

// Controller for in chat (main loop)
void join_controller(frame* front, frame* back)
{
    // get chat UI up
    render_screen(SCREEN_CHAT, back);

    // Setting up poll to get char inputs read
    struct pollfd pfd;
    pfd.fd = STDIN_FILENO;
    pfd.events = POLLIN;

    char buffer[256];

    while (true) {
        int ret = poll(&pfd, 1, 12);

        // Some error signal, can maybe use this for resizing too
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

                // any incoming messages?
                // forward to others & display in back 

                // Update display

                if (strncmp(buffer, "q", 1) == 0) {
                    break;
                } 

            } else {
                break;
            }

        } 

        // Update the tui
        update_display(front, back);

    }
    // clean up chat room, send disconnect packet to all connected, go back to main menu.
}
