/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:58 by mintan            #+#    #+#             */
/*   Updated: 2025/11/25 12:19:29 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Client.hpp"

/* Constructors and Destructor */
Client::Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz):
	_sockfd(sockFD), _cliAddr(cliAddr), _cliAddrSz(cliAddrSz), _bufferRecv("")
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

/* Description: Receives message, clean up the message, and append to buffer */
int	Client::recvMsg()
{
	char		buf[CLIENT_BUFFSZ];
	std::string	msg;
	int			bRead;

	const char	*bufSend;
	std::string	sendMsg("Welcome to IRC!\r\n");
	size_t		sendSz;

	bufSend = sendMsg.data();

	bRead = recv(this->_sockfd, buf,sizeof(buf), MSG_DONTWAIT);
	if (bRead > 0)
	{
		msg = std::string(buf).substr(0, bRead);
		this->_bufferRecv.append(msg);
		//process the commands here or outside
		std::cout << "this->_buffer: " << this->_bufferRecv << std::endl;


		sendSz = send(this->_sockfd, bufSend, sizeof(bufSend), 0);
		std::cout << "Bytes sent " << sendSz << std::endl;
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

size_t		Client::getBufferSendSz()	const
{
	return (this->_bufferSend.size());
}
