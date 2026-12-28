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

// pretty much the same with a mutex for thread saftey 
typedef struct {
    Message messages[50];
    int head;
    int tail;
    int size;
    pthread_mutex_t lock;
} MessageQueue;

TextBox* create_textbox();
void add_message(TextBox* box, char* message, char* user);



#endif // TEXTCHAT_H