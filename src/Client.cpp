/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:58 by mintan            #+#    #+#             */
/*   Updated: 2025/11/16 19:29:40 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Client.hpp"

/* Constructors and Destructor */
Client::Client(): _sockfd(-1)
{
	std::cout << "Creating client" << std::endl;
	this->_cliAddrSz = sizeof(this->_cliAddr);
	return;
}

Client::~Client()
{
	std::cout << "Destroying client" << std::endl;
	if (this->_sockfd != -1)
		close (this->_sockfd);
	return;
}

/* Setters */
void	Client::setSockfd(int fd)
{
	this->_sockfd = fd;
}

/* Getters */
struct sockaddr_in*	Client::getCliAddr()
{
	return (&(this->_cliAddr));
}

socklen_t*	Client::getCliAddrSz()
{
	return (&(this->_cliAddrSz));
}
