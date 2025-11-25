/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:18 by mintan            #+#    #+#             */
/*   Updated: 2025/11/25 12:11:17 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_H
# define CLIENT_H

#include "Server.hpp"
#include "Definitions.hpp"


class Client
{
	public:
		Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz);
		~Client();
		//copy constructor for adding a new client in server accept

		/* Setters */
		void				setSockfd(int fd);
		int					recvMsg();
		int					sendMsg();

		/* Getters */
		struct sockaddr_in*	getCliAddr();
		socklen_t*			getCliAddrSz();
		size_t				getBufferSendSz()	const;

		// int					_sockfd;




	private:
		int					_sockfd;
		struct sockaddr_in	_cliAddr;
		socklen_t			_cliAddrSz;
		//add a buffer and getters and setters for this buffer
		//pobably add an append function also
		//probably have some sort of timer to check for timeout



		/* Members */
		std::string			_bufferRecv;
		std::string			_bufferSend;





};





#endif
