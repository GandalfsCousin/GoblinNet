/// @file textchat.h
/// @author Alexander Wallace
/// 

#ifndef TEXTCHAT_H
#define TEXTCHAT_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <poll.h>
#include <errno.h>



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


typedef struct {
    char* message;
    char* user;
} Message;


// match users and text indicies
typedef struct {
    Message* messages;
    int size;
    int maxSize;
    int head;
    int tail;
} TextBox;


TextBox* create_textbox();
void add_message(TextBox* box, char* message, char* user);
Message* get_first_message(TextBox* box);

#endif // TEXTCHAT_H