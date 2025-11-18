/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:58 by mintan            #+#    #+#             */
/*   Updated: 2025/11/18 11:15:49 by mintan           ###   ########.fr       */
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

/* Description: xx write later */
int	Client::recvMsg()
{
	char		buf[CLIENT_BUFFSZ];
	std::string	msg;
	int			bRead;

	bRead = recv(this->_sockfd, buf,sizeof(buf), MSG_DONTWAIT);
	//clean up the buffer

	if (bRead >= 0)
		this->_buffer.append(std::string(buf));

	std::cout << "Received string: " << this->_buffer << std::endl;
	sleep(5000);
	return (bRead);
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
