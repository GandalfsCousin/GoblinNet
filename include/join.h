/// @file join.h
/// @author Alexander Wallace
/// 

#ifndef JOIN_H
#define JOIN_H

#include <pthread.h>
#include <poll.h>
#include <errno.h>

#include "tui.h"
#include "host.h"
#include "tcpconnections.h"


void join_establish_chat(char* name, frame* front, frame* back);
void join_controller(frame*, frame*, int);

#endif // JOIN_H