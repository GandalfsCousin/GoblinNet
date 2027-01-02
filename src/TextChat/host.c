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
    chatInfo->userIDc = 0; 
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

    // cheeky place to set up listening thread and thread
    TextBox* queueMessages = create_textbox();

    IncMsgQ* msgQueue = malloc(sizeof(IncMsgQ));
    msgQueue->messages = queueMessages;
    msgQueue->newMsg = false;
    
    // Sets up the lock
    if (pthread_mutex_init(&msgQueue->lock, NULL) != 0) {
        perror("pthread_mutex_init");
        return;
    }

    ThreadServerInfo* data = malloc(sizeof(ThreadServerInfo));
    data->fdServer = chatroom->serverFD;
    data->queue = msgQueue;
    data->chat = chatroom;
    pthread_t threadID;
    pthread_create(&threadID, NULL, process_connections, data);
    pthread_detach(threadID);
    
    ChatMode mode = CHAT_COMMAND;

    char input[256] = {0};
    size_t inputLen = 0;

    int cusorClock = 0;
    bool cursor = false;

    // Setting up poll to get char inputs read
    struct pollfd pfd;
    pfd.fd = STDIN_FILENO;
    pfd.events = POLLIN;

    while (true) {
        int ret = poll(&pfd, 1, 12);

        // Some error signal, can maybe use this for resizing too
        if (ret == -1) {
            if (errno == EINTR) continue; // Interrupted by signal, retry
            // Means control D works to exit safe
            break;
        }

        // heyboard input
        if (ret > 0 && (pfd.revents & POLLIN)) {
            
            char buffer[256];

            ssize_t bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer) - 1);

            if (bytes_read <= 0) break;
            
            buffer[bytes_read] = '\0';

            char c = buffer[0];

            if (mode == CHAT_COMMAND) {
                if (c == '\n' || c == '\r') {
                    mode = CHAT_TYPING;
                    inputLen = 0;
                    input[0] = '\0';
                }
                else if (c == 'q') {
                    // EXIT
                    break;
                }
            } else if (mode == CHAT_TYPING) {
                if (c == '\n' || c == '\r') {
                    // Exit chat and send message
                    if (inputLen > 0) {
                        add_message(history, input, chatroom->hostID->name);
                        
                        // Send message to connected clients here
                        send_to_all_connected(chatroom, input);
                    }

                    inputLen = 0;
                    input[0] = '\0';

                    // clear buffer
                    render_input_box(back, input, back->width-2, back->height - 2, 2, false);

                }
                else if (c == 127 || c == '\b') {

                    if (inputLen > 0) {
                        input[--inputLen] = '\0';
                    }

                }
                else if (c == 27 || c == '\033') {
                    mode = CHAT_COMMAND;
                    
                    inputLen = 0;
                    input[0] = '\0';

                    // clear buffer
                    render_input_box(back, input, back->width-2, back->height - 2, 2, false);
                }
                else if (inputLen < sizeof(input) - 1) {

                    input[inputLen++] = c;
                    input[inputLen] = '\0';

                }
            
            }
            
        } 

        // Check to see if any new messages
        pthread_mutex_lock(&msgQueue->lock);

        if (msgQueue->newMsg) {
            Message* msg;

            while ((msg = get_first_message(msgQueue->messages)) != NULL) {
                add_message(history, msg->message, msg->user);
            }

            msgQueue->newMsg = false;
        }

        pthread_mutex_unlock(&msgQueue->lock);


        // Update chat history
        load_main_chatbox(back, history);
        
        // Render current input if typing
        if (mode == CHAT_TYPING) {
            render_input_box(back, input, back->width-2, back->height - 2, 2, cursor);
        }

        update_display(front, back);

        cusorClock++;
        if (cusorClock >= 80) {
            cursor = !cursor;
            cusorClock = 0;
        }
    }
    // clean up chat room, send disconnect packet to all connected, go back to main menu.
    close_listening_port(chatroom->serverFD);
}

void send_to_all_connected(ChatInfo* chatroom, char* message)
{
    for (int i = 0; i < chatroom->userIDc; i++) {
        dprintf(chatroom->userIDs[i]->clientFD, message);
    }
}