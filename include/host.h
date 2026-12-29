/// @file host.h
/// @author Alexander Wallace
/// 

#ifndef HOST_H
#define HOST_H

#include <pthread.h>
#include <poll.h>
#include <errno.h>


#include "tui.h"
#include "textchat.h"
#include "tcpconnections.h"


typedef enum {
    CHAT_COMMAND,
    CHAT_TYPING
} ChatMode;


void host_establish_chat(char*, frame*, frame*);
void host_controller(ChatInfo*, frame*, frame*);
void send_to_all_connected(ChatInfo*, char*);

#endif // HOST_H