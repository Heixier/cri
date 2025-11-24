/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:58 by mintan            #+#    #+#             */
/*   Updated: 2025/11/25 00:59:22 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Client.hpp"

/* Constructors and Destructor */
Client::Client(): _sockfd(-1), _buffer("")
{
	std::cout << "Creating client" << std::endl;
	this->_cliAddrSz = sizeof(this->_cliAddr);
	return;
}

Client::Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz):
	_sockfd(sockFD), _cliAddr(cliAddr), _cliAddrSz(cliAddrSz), _buffer("")
{
	std::cout << "Creating client withg FD: " << sockFD << std::endl;
	return;
}

Client::~Client()
{
	std::cout << "Destroying client with fd: " << this->_sockfd << std::endl;
	return;
}

/* Setters */
void	Client::setSockfd(int fd)
{
	this->_sockfd = fd;
}

/* Description: Receives message, clean up the message, and append to buffer */
int	Client::recvMsg()
{
	char		buf[CLIENT_BUFFSZ];
	std::string	msg;
	int			bRead;

	bRead = recv(this->_sockfd, buf,sizeof(buf), MSG_DONTWAIT);
	if (bRead > 0)
	{
		msg = std::string(buf).substr(0, bRead);
		this->_buffer.append(msg);
		//process the commands here
		std::cout << "this->_buffer: " << this->_buffer << std::endl;


		// const char *msg = "Welcome to IRC!\r\n";
		// send(this->_sockfd, msg, sizeof(msg), 0);
	}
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
