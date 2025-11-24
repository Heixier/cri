/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiah <rsiah@42singapore.sg>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:18 by mintan            #+#    #+#             */
/*   Updated: 2025/11/21 12:17:59 by rsiah            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_H
# define CLIENT_H

#include "Server.hpp"
#include "Definitions.hpp"


class Client
{
	public:
		Client();
		Client(const dummyClient& dummy);
		~Client();
		//copy constructor for adding a new client in server accept

		/* Setters */
		void				setSockfd(int fd);
		int					recvMsg();
		void				attemptRegistration();

		/* Getters */
		struct sockaddr_in*	getCliAddr();
		socklen_t*			getCliAddrSz();
		bool				isRegistered();











	private:
		bool				_registered;
		int					_sockfd;
		struct sockaddr_in	_cliAddr;
		socklen_t			_cliAddrSz;
		//add a buffer and getters and setters for this buffer
		//pobably add an append function also
		//probably have some sort of timer to check for timeout

		/* Members */

		std::string			_buffer;

		std::string			_password;
		std::string			_username;
		std::string			_realname;
		
		std::string			_nickname;
};





#endif
