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