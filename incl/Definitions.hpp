#ifndef DEFINITIONS_HPP
#define DEFINITIONS_HPP

#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <cstring>
#include <iostream>
#include <sstream>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <cstddef>
#include <fcntl.h>
#include <vector>
#include <set>
#include <list>
#include <map>
#include <iterator>
#include <poll.h>
#include <csignal>
#include <utility>
#include <algorithm>

extern volatile sig_atomic_t g_term;

#define ERR_NOARG "[ERROR] This programme must be run with 2 input arguments"
#define ERR_INVALPORT "[ERROR] The provided port number is invalid"
#define ERR_SOCKCREATEFAILED "[ERROR] Socket creation failed: "
#define ERR_SOCKOPTFAILED "[ERROR] Set socket options failed: "
#define ERR_SOCKBINDFAILED "[ERROR] Socket binding to address failed: "
#define ERR_SOCKLISTENFAILED "[ERROR] Mark socket for listening failed: "
#define ERR_SOCKSETNONBLOCKFAILED "[ERROR] Set socket as non-blocking failed: "
#define ERR_POLLFAILED "[ERROR] Polling failed: "


#define KEY_456 "Message"

#define PORT_MIN 1024
#define PORT_MAX 65535
#define CLIENT_BUFFSZ 1000
#define MSG_MAX_LEN 510 // -2 because of /r/n
#define SERVER_NAME "cri.irc.net"

// Not sure where to put structs; can shift later

// Dummy client
typedef struct s_dummy
{
	int fd;
	struct sockaddr_in addr;
	socklen_t addrSz;
	
}	dummyClient;

#endif
