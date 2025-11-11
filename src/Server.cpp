/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 14:43:26 by mintan            #+#    #+#             */
/*   Updated: 2025/11/11 10:09:35 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Server.hpp"

/* Constructors and Destructor */
Server::Server(int port, std::string password):
	_port(port), _password(password)
{
	this->_setupSocket();
	return;
}

Server::~Server()
{
	std::cout << "Destroying server obj" << std::endl;
	//close the opened sockets here
	return;
}

/* Socket-setup functions */
void	Server::_socketSetupErrHandling(bool closeFD, std::string msg)
{
	if (closeFD)
		close(this->_sockfd);
	throw(std::runtime_error(msg));
}




void	Server::_setupSocket()
{
	int	yesOption;

	this->_sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (this->_sockfd == -1)
		this->_socketSetupErrHandling(false, ERR_SOCKCREATEFAILED + \
		std::string(std::strerror(errno)));

	// Allows a port to be reused quickly if even if it is in TIME_WAIT
	yesOption = 1;
	if (setsockopt(this->_sockfd, SOL_SOCKET, SO_REUSEADDR, &yesOption,\
	sizeof(yesOption)) == -1)
		this->_socketSetupErrHandling(true, ERR_SOCKOPTFAILED + \
		std::string(std::strerror(errno)));

	if (this->_bindSocket() == -1)
		this->_socketSetupErrHandling(true, ERR_SOCKBINDFAILED + \
		std::string(std::strerror(errno)));

	if (listen(this->_sockfd, SOMAXCONN) == -1)
		this->_socketSetupErrHandling(true, ERR_SOCKLISTENFAILED + \
		std::string(std::strerror(errno)));

	//set socket as non-blocking
	if (fcntl(this->_sockfd, F_SETFL, O_NONBLOCK) == -1)
		this->_socketSetupErrHandling(true, ERR_SOCKSETNONBLOCKFAILED + \
		std::string(std::strerror(errno)));

	//
	std::cout << "Socket FD: " << this->_sockfd << std::endl;

	this->_addServerSocketToPFDs();

	std::cout << "Socket FD in pollfd vector: " << this->_pollfdsVec[0].fd << std::endl;






	std::cout << "listen success" << std::endl;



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

/* Description: adds a pollfd object to a vector of poll fds
*/
void	Server::_addServerSocketToPFDs()
{
	struct	pollfd	serverPFD;

	serverPFD.fd = this->_sockfd;
	serverPFD.events = POLLIN;
	this->_pollfdsVec.push_back(serverPFD);
}
