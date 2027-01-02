#include "tcpconnections.h"

/**
 * Controler function for opening and listening to specified port
 * @param port Port to listen on
 * @returns Port file descriptor for open port
 */
int open_listening_port(char* port)
{
    struct addrinfo* ai = 0;
    struct addrinfo hints;

    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_family = AF_INET; // IPv4
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE; // All inputs

    if ((getaddrinfo(NULL, port, &hints, &ai))) {
        freeaddrinfo(ai);
        exit_listen_port_error(port); // Could not determine address
    }

    // Create a socket
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        freeaddrinfo(ai);
        exit_listen_port_error(port);
    }

    // Allow address (port number) to be reused immediately
    int optVal = 1;
    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &optVal, sizeof(int))
            < 0) {
        freeaddrinfo(ai);
        exit_listen_port_error(port);
    }

    // Bind socket to address
    if (bind(listenfd, ai->ai_addr, sizeof(struct sockaddr)) < 0) {
        freeaddrinfo(ai);
        exit_listen_port_error(port);
    }

    // Indicate willingness to listen on socket - connections can now be queued
    if (listen(listenfd, SOMAXCONN) < 0) {
        freeaddrinfo(ai);
        exit_listen_port_error(port);
    }

    freeaddrinfo(ai);
    return listenfd;
}


void close_listening_port(int listenfd)
{
    close(listenfd);
}


/**
 * Main thread function to listen to Goblin Net Port for messages
 * @param arg MUST pass in *ThreadServerInfo
 */
void* process_connections(void* arg)
{
    // Get stuff out of thread data package
    int fdServer = (*(ThreadServerInfo*)arg).fdServer;
    IncMsgQ* msgQueue = (*(ThreadServerInfo*)arg).queue;
    ChatInfo* chatRoom = (*(ThreadServerInfo*)arg).chat;
    free(arg);

    int fd;
    struct sockaddr_in fromAddr;
    socklen_t fromAddrSize;

    // Repeatedly accept connections 
    while (1) {
        fromAddrSize = sizeof(struct sockaddr_in);
        // Block, waiting for a new connection. (fromAddr will be populated
        // with address of client)
        fd = accept(fdServer, (struct sockaddr*)&fromAddr, &fromAddrSize);
        if (fd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // Turn our client address into a hostname and print out both
        // the address and hostname as well as the port number
        char hostname[NI_MAXHOST];
        int error = getnameinfo((struct sockaddr*)&fromAddr, fromAddrSize,
                hostname, NI_MAXHOST, NULL, 0, 0);
        if (error) {
            fprintf(stderr, "Error getting hostname: %s\n",
                    gai_strerror(error));
        } else {
            char* msg = NULL;
            if (asprintf(&msg,
                    "Accepted connection from %s (%s), port %d\n",
                    inet_ntoa(fromAddr.sin_addr), hostname,
                    ntohs(fromAddr.sin_port)) == -1) {
                perror("asprintf");
            }

            pthread_mutex_lock(&msgQueue->lock);
            add_message(msgQueue->messages, msg, "SERVER");
            msgQueue->newMsg = true;
            pthread_mutex_unlock(&msgQueue->lock);

        }

        // Make new user ID
        TextUserID* user = malloc(sizeof(TextUserID));
        user->clientFD = fd;

        // Put user in chatroom
        if (chatRoom->userIDc < 10) {
            // This is bad as if people leave it wont remove them, fine for now
            chatRoom->userIDs[chatRoom->userIDc] = user;
            chatRoom->userIDc++;
        }
        else{
            //! Should send back a full message
            continue;
        }

        // Get new thread to handle just this client
        ThreadData* data = malloc(sizeof(ThreadData));
        data->fd = fd;
        data->queue = msgQueue;
        data->user = user;
        pthread_t threadID;
        pthread_create(&threadID, NULL, listen_for_messages, data);
        pthread_detach(threadID);
    }
}

/**
 * Main thread function to listen to Goblin Net Port for messages
 * @param arg MUST pass in ThreadData*
 */
void* listen_for_messages(void* arg)
{
    ThreadData* data = (ThreadData*)arg;
    int fd = data->fd;
    IncMsgQ* msgQueue = data->queue;

    free(data);

    char buffer[1024];
    ssize_t numBytesRead;

    // Repeatedly read data arriving from client
    while ((numBytesRead = read(fd, buffer, 1024)) > 0) {
        // Note (int) numBytesRead is unsafe
        char* msg = malloc(numBytesRead + 2);
        snprintf(msg, numBytesRead + 2, "%.*s\n", (int)numBytesRead, buffer);
        // need to malloc check
        pthread_mutex_lock(&msgQueue->lock);
        add_message(msgQueue->messages, msg, "TEMP");
        msgQueue->newMsg = true;
        pthread_mutex_unlock(&msgQueue->lock);
    }
    // error or EOF - client disconnected

    pthread_mutex_lock(&msgQueue->lock);
    add_message(msgQueue->messages, "User has left the chat", "SERVER");
    msgQueue->newMsg = true;
    pthread_mutex_unlock(&msgQueue->lock);

    if (numBytesRead < 0) {
        // Error code got UNGRACEFUL EXIT
        exit_read_thread_error();
    }

    // client has exited
    fflush(stdout);
    close(fd);
    return NULL;
}



/**
 * Connects to local host server on port number given
 * If cannot connect, exit with exit_connection_error
 * @param port Port of the server to connent to
 * @param ip IP of the server to connect to
 * @returns file descriptor of server connection file, or -1 if error
 */
int connect_to_server(char* ip, char* port)
{
    struct addrinfo* ai = 0;
    struct addrinfo hints;
    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_family = AF_INET; // IPv4
    hints.ai_socktype = SOCK_STREAM;

    int err;
    if ((err = getaddrinfo(ip, port, &hints, &ai))) {
        // Could not find server
        freeaddrinfo(ai);
        return -1;
    }

    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (connect(fd, ai->ai_addr, sizeof(struct sockaddr))) {
        // Could not connect
        close(fd);
        freeaddrinfo(ai);
        return -1;
    }

    freeaddrinfo(ai); //? Shoudl'nt need anymore?
    return fd;
}