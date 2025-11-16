/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 14:43:26 by mintan            #+#    #+#             */
/*   Updated: 2025/11/16 19:06:58 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Server.hpp"
#include "../incl/Client.hpp"


/* Constructors and Destructor */
Server::Server(int port, std::string password):
	_port(port), _password(password), _sockfd(-1)
{
	this->_setupSocket();
	this->_handlePollEvents();
	return;
}

Server::~Server()
{
	std::cout << "Destroying server obj" << std::endl;
	//close the opened sockets here
	return;
}

/* Socket-setup functions */
void	Server::_socketSetupErrHandling(std::string msg)
{
	if (this->_sockfd != -1)
		close(this->_sockfd);
	throw(std::runtime_error(msg));
}



/* Description: Sets up the socket for listening and starts polling
*/
void	Server::_setupSocket()
{
	int	yesOption;

	this->_sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (this->_sockfd == -1)
		this->_socketSetupErrHandling(ERR_SOCKCREATEFAILED + \
		std::string(std::strerror(errno)));

	// Allows a port to be reused quickly if even if it is in TIME_WAIT
	yesOption = 1;
	if (setsockopt(this->_sockfd, SOL_SOCKET, SO_REUSEADDR, &yesOption,\
	sizeof(yesOption)) == -1)
		this->_socketSetupErrHandling(ERR_SOCKOPTFAILED + 
		std::string(std::strerror(errno)));

	if (this->_bindSocket() == -1)
		this->_socketSetupErrHandling(ERR_SOCKBINDFAILED + \
		std::string(std::strerror(errno)));

	if (listen(this->_sockfd, SOMAXCONN) == -1)
		this->_socketSetupErrHandling(ERR_SOCKLISTENFAILED + \
		std::string(std::strerror(errno)));

	//set socket as non-blocking -> To check after tryig out accept()
	if (fcntl(this->_sockfd, F_SETFL, O_NONBLOCK) == -1)
		this->_socketSetupErrHandling(ERR_SOCKSETNONBLOCKFAILED + \
		std::string(std::strerror(errno)));


	this->_addSocketToPFDs(this->_sockfd, POLLIN);

	//delete later
	std::cout << "Data to check" << std::endl;
	std::cout << "Server socket FD:" << this->_sockfd << std::endl;
	std::cout << "Check POLLIN: " << POLLIN << std::endl;
	std::cout << "Check POLLERR: " << POLLERR << std::endl;
	std::cout << "Check POLLHUP: " << POLLHUP << std::endl;
	std::cout << "Check POLLNVAL: " << POLLNVAL << std::endl;
	std::cout << "Check pollfdsize: " << this->_pollfdsVec.size() << std::endl;

	//Start polling
	if (poll(this->_pollfdsVec.data(), this->_pollfdsVec.size(), -1) == -1)
		this->_socketSetupErrHandling(ERR_POLLFAILED + \
		std::string(std::strerror(errno)));
}

/* Description: binds the created listening socket to an address. The struct
   is declared locally because if bind() succeeds, the kernel would have copied
   the address information internally
*/
int	Server::_bindSocket()
{
	struct sockaddr_in	servAddr;

	memset(&servAddr, 0, sizeof(servAddr));
	servAddr.sin_family = AF_INET;
	servAddr.sin_port = htons(this->_port);
	servAddr.sin_addr.s_addr = INADDR_ANY;
	return (bind(this->_sockfd, (const struct sockaddr*)&servAddr,\
	sizeof(servAddr)));
}

/* Description: adds a pollfd object to a vector of poll fds. Used at the
   start to add the server listening socket FD. Subsequently used to add the 
   client FD when accepting a new connection
*/
void	Server::_addSocketToPFDs(int FD, short events)
{
	struct	pollfd	serverPFD;

	serverPFD.fd = FD;
	serverPFD.events = events;
	this->_pollfdsVec.push_back(serverPFD);
}


/* Description: Loops through pollfdsVec to check if there are any activities
*/
void	Server::_handlePollEvents()
{
	for (itVecPFD it = this->_pollfdsVec.begin(); it != this->_pollfdsVec.end(); ++it)
	{
		std::cout << "Sock FD: " << it->fd << std::endl;

		switch (it->revents)
		{
			case POLLIN:
				if (it->fd == this->_sockfd)
				{
					//do smth here
					std::cout << "POLLIN on the server listening port" << std::endl;
					this->_acceptClient();
				}
				break;
			case POLLHUP:
				/* code */
				///do smth here
				break;

			default:
				break;
		}
	}
}

/* Description: Accepts a new client and creates a new Client object to add
   into the _clients map
*/

void	Server::_acceptClient()
{
	struct sockaddr_in	cliAddr;
    
    socklen_t			cliLen;
	int					cliFD;
    Client              *cli;

    cli = new Client();
    std::cout << "Addr of new client: " << cli << std::endl;
    std::cout << "Addr of cliAddr struct in cli object: " << cli->getCliAddr() << std::endl;
	
	cliLen = sizeof(cliAddr);
	cliFD = accept(this->_sockfd, (struct sockaddr*)&cliAddr, &cliLen);
	
	std::cout << "Client FD: " << cliFD << std::endl;
	std::cout << "Client Port: " << cliAddr.sin_port << std::endl;
	std::cout << "Client Address: " << cliAddr.sin_addr.s_addr << std::endl;

	
	
}
