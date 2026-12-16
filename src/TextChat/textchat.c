// Just for common stuff between Host and Join chats


#include "textchat.h"

TextBox* create_textbox()
{
    TextBox* box = malloc(sizeof(TextBox));
    box->maxSize = 50;
    box->size = 0;

    char** text = calloc(box->maxSize, sizeof(char*));
    char** users = calloc(box->maxSize, sizeof(char*)); 
    
    box->text = text;
    box->users = users;

    box->head = 0;
    box->tail = 0;

    return box;
}

void add_message(TextBox* box, char* message, char* user)
{

    if (box->size == box->maxSize) {
        free(box->text[box->head]);
        free(box->users[box->head]);

        box->text[box->head] = NULL;
        box->users[box->head] = NULL;

        box->head = (box->head + 1) % box->maxSize;
        box->size--;
    }

    box->text[box->tail] = strdup(message);
    box->users[box->tail] = strdup(user);

    box->tail = (box->tail + 1) % box->maxSize;
    box->size++;
}

