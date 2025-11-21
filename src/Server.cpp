/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:30:08 by mintan            #+#    #+#             */
/*   Updated: 2025/11/21 13:15:00 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../incl/Server.hpp"
#include "../incl/Client.hpp"

int	gSigStat = 0;

/* Constructors and Destructor */
Server::Server(int port, std::string password):
	_port(port), _password(password), _sockfd(-1)
{
	std::cout << "Global signal: " << gSigStat << std::endl;
	this->_setupSocket();
	this->_handlePollEvents();
	return;
}

Server::~Server()
{
	std::cout << "Destroying server obj" << std::endl;
	this->_closeSocks();
	// this->_deleteCli();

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
	std::cout << "Check pollfdsize: " << this->_pollfdsVec.size() << std::endl;
	std::cout << "No. of clients in map of clients: " << this->_clients.size() << std::endl;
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
	// itMapCli	itMapCli;
	// int			readRes;


	//Start polling -> set this in a big loop and use signals to break out of the loop
	while (!g_term)	//Change to signals later
	{
		if (poll(this->_pollfdsVec.data(), this->_pollfdsVec.size(), -1) == -1)
			this->_socketSetupErrHandling(ERR_POLLFAILED + \
			std::string(std::strerror(errno)));

		for (itVecPFD it = this->_pollfdsVec.begin(); it != this->_pollfdsVec.end();)
		{
			std::cout << "in pollfd loop. Checking FD: " << it->fd << std::endl;
			switch (it->revents)
			{
				case POLLIN:
					std::cout << "POLLIN Case" << std::endl;

					if (it->fd == this->_sockfd)	//for server listening socket
					{
						//do smth here
						// std::cout << "POLLIN on the server listening port" << std::endl;
						this->_acceptClient();
						++it;
						std::cout << "No. of clients in map of clients: " << this->_clients.size() << std::endl;
						for (itMapCli it = this->_clients.begin(); it != this->_clients.end(); ++it)
						{
							std::cout << "Keys in map: " << it->first << std::endl;
							std::cout << "Check client obj: " << it->second._sockfd << std::endl;
							std::cout << "outside accept: Client address: " << it->second.getCliAddr()->sin_addr.s_addr << std::endl;
							std::cout << "outside accept: Client port: " << it->second.getCliAddr()->sin_port << std::endl;

						}
						sleep(5000);
					}
					else							//case for client sockets
					{
						// itMapCli = this->_clients.find(it->fd);
						// readRes = itMapCl->second.recvMsg();
						// if (readRes == 0)
						// {
						// 	//client connection closed. Some sort of handling
						// 	//delete client, remove from map,remove fd from tracking
						// 	std::cout << "in close conn " << std::endl;
						// 	it = this->_closeClientConn(it);

						// }
						// else if (readRes == -1 &&
						// (errno != EAGAIN && errno != EWOULDBLOCK))
						// {
						// 	std::cout << "in recv eagain and ewoudlblock " << std::endl;

						// 	++it;//real error encountered. Errno not eagain or ewouldblock
						// }
						// else
						// {
						// 	std::cout << "in pollin from other clients " << std::endl;

						// 	++it;
						// }
					}
					break;
				case POLLHUP:
					/* code */
					///do smth here
					std::cout << "Case POLLHUP" << std::endl;

					++it;
					break;

				default:
					++it;
					std::cout << "Default case" << std::endl;
					break;
			}
		}
	}
	std::cout << "Signal stop\n";
}

/* Description: Loops through the listening queue until there are no new clients.
   Accepts a new client and creates a new Client object to add
   into the _clients map
*/

void	Server::_acceptClient()
{
	int			cliFD;

	while (true)	//signal
	{
		// Client		*cli;
		Client			cli;

		// cli = new Client();
		// cliFD = -1;
		// cliFD = accept(this->_sockfd, (struct sockaddr*)cli->getCliAddr(),
		// cli->getCliAddrSz());

		cliFD = accept(this->_sockfd, (struct sockaddr*)cli.getCliAddr(),\
		cli.getCliAddrSz());
		if (cliFD >= 0)
		{
			cli.setSockfd(cliFD);
			this->_addSocketToPFDs(cliFD, POLLIN);
		 	this->_clients.insert(mapCli::value_type(cliFD, cli));
			std::cout << "inside accept: Client address: " << cli.getCliAddr()->sin_addr.s_addr << std::endl;
			std::cout << "inside accept: Client port: " << cli.getCliAddr()->sin_port << std::endl;

			continue;
		}
		if (errno == EAGAIN || errno == EWOULDBLOCK)
		{
			//no more client connection request in the queue; go back to poll
			break;
		}
		else
		{
			//real error; need to do some error handling
			break;
		}


		// if (cliFD >= 0)
		// {
		// 	cli->setSockfd(cliFD);
		// 	if (fcntl(cliFD, F_SETFL, O_NONBLOCK) == -1)
		// 	{
		// 		//error handling if setting the client socket fd as non-blocking fails
		// 		//need to delete the created client object
		// 	}
		// 	this->_addSocketToPFDs(cliFD, POLLIN);
		// 	this->_clients.insert(mapCli::value_type(cliFD, cli));
		// 	continue;
		// }
		// if (errno == EAGAIN || errno == EWOULDBLOCK)
		// {
		// 	//no more client connection request in the queue; go back to poll
		// 	delete (cli);
		// 	break;
		// }
		// else
		// {
		// 	//real error; need to do some error handling
		// 	delete (cli);
		// 	break;
		// }
	}
}


// Server::itVecPFD	Server::_closeClientConn(itVecPFD &cli)
// {
// 	//may need to print something, send something?
// 	itMapCli	itMapRem;

// 	itMapRem = this->_clients.find(cli->fd);
// 	delete (itMapRem->second);
// 	this->_clients.erase(itMapRem);
// 	close (cli->fd);
// 	this->_pollfdsVec.erase(cli);



// 	// std::cout << "Check pollfdsize: " << this->_pollfdsVec.size() << std::endl;
// 	// std::cout << "No. of clients in map of clients: " << this->_clients.size() << std::endl;
// 	return (this->_pollfdsVec.erase(cli));

// }









/* Clean up functions */
void	Server::_closeSocks()
{
	for (itVecPFD it = this->_pollfdsVec.begin(); it != this->_pollfdsVec.end(); ++it)
		close(it->fd);
}

// void	Server::_deleteCli()
// {
// 	for (itMapCli it = this->_clients.begin(); it != this->_clients.end(); ++it)
// 		delete (it->second);
// }
