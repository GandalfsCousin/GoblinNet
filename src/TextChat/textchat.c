// Just for common stuff between Host and Join chats


#include "textchat.h"

TextBox* create_textbox()
{
    TextBox* box = malloc(sizeof(TextBox));
    box->maxSize = 50;
    box->size = 0;

    Message* messages = calloc(box->maxSize, sizeof(Message));
    
    box->messages = messages;

    box->head = 0;
    box->tail = 0;

    return box;
}

void add_message(TextBox* box, char* message, char* user)
{

    if (box->size == box->maxSize) {
        free(box->messages[box->head].message);
        free(box->messages[box->head].user);


        box->head = (box->head + 1) % box->maxSize;
        box->size--;
    }

    box->messages[box->tail].message = strdup(message);
    box->messages[box->tail].user = strdup(user);

    box->tail = (box->tail + 1) % box->maxSize;
    box->size++;
}


Message* get_first_message(TextBox* box)
{
    if (box->size == 0) {
        // no more messages
        return NULL;
    }

    Message* msg = &box->messages[box->head];

    box->head = (box->head + 1) % box->maxSize;
    box->size--;

    return msg;
}