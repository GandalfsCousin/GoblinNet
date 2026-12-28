#include "host.h"

// Entry point from main, creates the network backend putting it in struct
void host_establish_chat(char* name, frame* front, frame* back)
{
    clear_frame(back);
    
    update_display(front, back);

    // Pull up host UI 
    // Request port from user
    // Skipping this for the moment, focing to a deafult

    // make TextUserID for host
    TextUserID* hostID = malloc(sizeof(TextUserID));
    hostID->uid = 0;
    hostID->name = name;
    hostID->ip = "localhost";
    hostID->port = "8877";
    hostID->clientFD = 0;

    // open port to accept incoming traffic
    int listedFD = open_listening_port(hostID->port);

    // put ID and serveFD in chat Info and establish
    ChatInfo* chatInfo = malloc(sizeof(ChatInfo));
    TextUserID** userIDs = malloc(10*sizeof(TextUserID*)); // only allow max 10 connections
    chatInfo->hostID = hostID;
    chatInfo->userIDs = userIDs;
    chatInfo->userIDc = 1;
    chatInfo->serverFD = listedFD;
    
    // Pass off info to host_controller
    host_controller(chatInfo, front, back);
}

// Controller for in chat (main loop)
void host_controller(ChatInfo* chatroom, frame* front, frame* back)
{
    // get chat UI up
    render_screen(SCREEN_CHAT, back);

    // get chatbox
    TextBox* history = create_textbox();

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

                add_message(history, buffer, "Csmit863");

                if (strncmp(buffer, "q", 1) == 0) {
                    close_listening_port(chatroom->serverFD);
                    break;
                } 

            } else {
                break;
            }

        } 

        // process_connections(chatroom->serverFD);

        // Update the tui
        load_main_chatbox(back, history);
        update_display(front, back);

    }
    // clean up chat room, send disconnect packet to all connected, go back to main menu.
}
