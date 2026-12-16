// Okay, this needs to be self isolated to holding the entry point for hosting a chat


/// Struct holding all information related to the user
typedef struct {
    char* uid;
    char* name;
    char* ip;
    char* port;
    char* clientFD;
} TextUserID;


typedef struct {
    TextUserID* hostID;
    TextUserID** userIDs;
    int userIDc;
    int serverFD;
    char* name;
    char* password;
} ChatInfo;


// Entry point from main, creates the network backend putting it in struct
ChatInfo* host_establish_chat(char* name)
{

    // Pull up host UI 

    // Request port from user

    // make TextUserID for host

    // open port thread to accept incoming traffic

    // put ID and serveFD in chat Info and establish

    // Pass off info to host_controller

}

// Controller for in chat (main loop)
void host_controller(ChatInfo* chatroom)
{
    // get chat UI up

    // main loop

    // any incoming messages
    // display -> forward to others
    


}
