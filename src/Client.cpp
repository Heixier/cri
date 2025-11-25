/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:58 by mintan            #+#    #+#             */
/*   Updated: 2025/11/25 13:36:42 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Client.hpp"

/* Constructors and Destructor */
Client::Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz):
	_sockfd(sockFD), _cliAddr(cliAddr), _cliAddrSz(cliAddrSz), _bufferRecv(""),
	_bufferSend("Hello my yellow fellow\r\n")
{
	std::cout << "Creating client with FD: " << sockFD << std::endl;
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

/* Description: Receives message, clean up the message, and append to _bufferRecv */
int	Client::recvMsg()
{
	char		buf[CLIENT_BUFFSZ];
	std::string	msg;
	int			bRead;

	bRead = recv(this->_sockfd, buf,sizeof(buf), MSG_DONTWAIT);
	if (bRead > 0)
	{
		msg = std::string(buf).substr(0, bRead);
		this->_bufferRecv.append(msg);
		std::cout << "this->_buffer: " << this->_bufferRecv << std::endl;
	}
	return (bRead);
}

/* Description: Sends message, and clear out send bytes from _bufferSend */
int	Client::sendMsg()
{
	const char	*buf;
	size_t		bSent;

	buf = this->_bufferSend.data();
	bSent = send(this->_sockfd, buf, sizeof(buf), 0);	//double check if we need to use any flags for the send() later
	this->_bufferSend = this->_bufferSend.substr(bSent, this->_bufferSend.size() - bSent);
	return (bSent);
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

size_t		Client::getBufferSendSz()	const
{
	return (this->_bufferSend.size());
}
