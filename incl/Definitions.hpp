#ifndef DEFINITIONS_HPP
#define DEFINITIONS_HPP

#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <set>
#include <list>
#include <map>
#include <iterator>
#include <utility>
#include <algorithm>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <ctime>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>
#include <csignal>
#include <cstddef>

#include "colors.hpp"

extern volatile sig_atomic_t g_term;
#define ERR_SIGACTION "[ERROR] Signal handler cannot be initialised: "
#define ERR_NOARG "[ERROR] This programme must be run with 2 input arguments"
#define ERR_INVALPORT "[ERROR] The provided port number is invalid"
#define ERR_SOCKCREATEFAILED "[ERROR] Socket creation failed: "
#define ERR_SOCKOPTFAILED "[ERROR] Set socket options failed: "
#define ERR_SOCKBINDFAILED "[ERROR] Socket binding to address failed: "
#define ERR_SOCKLISTENFAILED "[ERROR] Mark socket for listening failed: "
#define ERR_SOCKSETNONBLOCKFAILED "[ERROR] Set socket as non-blocking failed: "
#define ERR_POLLFAILED "[ERROR] Polling failed: "

#define DEFAULT_SIGTERMQUIT "QUIT :"
#define DEFAULT_QUITMSG "To quit can be the most honest answer a tired spirit gives"
#define DEFAULT_PARTMSG "The pain of parting is nothing to the joy of meeting again"

#define PORT_MIN 1024
#define PORT_MAX 65535
#define CLIENT_BUFFSZ 1000
#define MSG_MAX_LEN 510 // -2 because of /r/n
#define NICKLEN 9
#define USERLEN 9
#define CHANNELLEN 42
#define CHANNELINDICATOR '#'
#define SERVERINDICATOR '#'

#define TOPICLEN 429 // Don't ask how I came up with these numbers
#define TARGMAX 4
#define CAPABILITIES "none lmao"
#define CMDSEPARATOR "\r\n"
#define MODES "itkol"

#define SERVER_NAME "cri.irc.net"
#define SERVER_PREPEND ":cri.irc.net "

// Not sure where to put structs; can shift later

// Dummy client
typedef struct s_dummy
{
	int fd;
	struct sockaddr_in addr;
	socklen_t addrSz;
}	dummyClient;

typedef struct s_modes
{
	bool adding;
	char flag;
	std::string arg;
}	t_mode;



#endif
