/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiah <rsiah@42singapore.sg>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:58 by mintan            #+#    #+#             */
/*   Updated: 2025/11/21 13:10:22 by rsiah            ###   ########.fr       */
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

Client::Client(const dummyClient& dummy): _registered(false), _sockfd(dummy.fd), _cliAddr(dummy.addr), _cliAddrSz(dummy.addrSz)
{
	_password.clear();
	_username.clear();
	_nickname.clear();
	_realname.clear();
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

/* Description: Receives message, clean up the message, and append to buffer */
int	Client::recvMsg()
{
	char		buf[CLIENT_BUFFSZ];
	std::string	msg;
	int			bRead;

	bRead = recv(this->_sockfd, buf,sizeof(buf), MSG_DONTWAIT);
	if (bRead == 0)
	{
		std::cout << "can send empty also" << std::endl;
	}

	if (bRead > 0)
	{
		msg = std::string(buf).substr(0, bRead);
		this->_buffer.append(msg);

		std::cout << "this->_buffer: " << this->_buffer << std::endl;

	}
	sleep(2);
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

bool Client::isRegistered() { return (_registered); }