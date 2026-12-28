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


/// Struct proteting all information for listening thread
typedef struct {
    int fdServer; ///< File descripter for the server port
    int fd; ///< File descripter for the listening port
} ThreadData;


int open_listening_port(char* port);
void close_listening_port(int listenfd);
void process_connections(int fdServer);
void* listen_for_messages(void* arg);
int connect_to_server(char* ip, char* port);


#endif // TCPCONNECTIONS_H