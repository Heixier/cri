/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mj <mj@student.42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 14:43:26 by mintan            #+#    #+#             */
/*   Updated: 2025/11/04 16:35:44 by mj               ###   ########.fr       */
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
void	Server::_setupSocket()
{
	int	yesOption;

	this->_sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (this->_sockfd == -1)
		throw(std::runtime_error(ERR_SOCKCREATEFAILED + \
		std::string(std::strerror(errno))));

	// Allows a port to be reused quickly if even if it
	yesOption = 1;
	if (setsockopt(this->_sockfd, SOL_SOCKET, SO_REUSEADDR, &yesOption,\
	sizeof(yesOption)) == -1)
		throw(std::runtime_error(ERR_SOCKOPTFAILED + \
		std::string(std::strerror(errno))));

	//bindSocket()

}

int	Server::_bindSocket()
{

}
