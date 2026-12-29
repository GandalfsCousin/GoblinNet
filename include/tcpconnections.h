/// @file connection.ch
/// @author Alexander Wallace
/// 

#ifndef TCPCONNECTIONS_H
#define TCPCONNECTIONS_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <ctype.h>
#include <pthread.h>
#include <fcntl.h>
#include <semaphore.h>
#include <signal.h>
#include <ifaddrs.h>
#include <stdbool.h>
#include "error.h"
#include "textchat.h"


// Message queue to pass to incomming connections to pass messages into
// 50 shouldddd be fine
typedef struct {
    TextBox* messages;
    bool newMsg;
    pthread_mutex_t lock;
} IncMsgQ;

/// Struct proteting all information for listening thread
typedef struct {
    int fd; ///< File descripter for the listening port
    IncMsgQ* queue;
    TextUserID* user;
} ThreadData;\

// To pass into "process_connections()"
typedef struct {
    int fdServer;
    IncMsgQ* queue;
    ChatInfo* chat;
} ThreadServerInfo;


int open_listening_port(char*);
void close_listening_port(int);
void* process_connections(void*);
void* listen_for_messages(void*);
int connect_to_server(char* ip, char* port);


#endif // TCPCONNECTIONS_H