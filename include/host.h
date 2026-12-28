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


/// Struct holding all information related to the user
typedef struct {
    int uid;
    char* name;
    char* ip;
    char* port;
    int clientFD;
} TextUserID;


typedef struct {
    TextUserID* hostID;
    TextUserID** userIDs;
    int userIDc;
    int serverFD;
    char* name;
    char* password;
} ChatInfo;



void host_establish_chat(char*, frame*, frame*);
void host_controller(ChatInfo*, frame*, frame*);

#endif // HOST_H