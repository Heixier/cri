/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 15:11:14 by mintan            #+#    #+#             */
/*   Updated: 2025/11/11 13:07:46 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef SERVER_H
# define SERVER_H

#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <cstddef>
#include <fcntl.h>
#include <vector>
#include <iterator>


#include <poll.h>

#include "Definitions.hpp"

class Server
{
	public:
		Server(int port, std::string password);
		~Server();

	/* Type Definitions - Alias */
	typedef	std::vector<struct pollfd>				vecPFD;
	typedef	std::vector<struct pollfd>::iterator	itVecPFD;




	private:
		/* Unused OCF */	//reconsider if we want to implement later
		Server();
		Server(Server const &src);
		Server		operator=(Server const &src);

		/* Input arguments */
		int			_port;
		std::string	_password;

		/* Socket-setup functions */
		void	_socketSetupErrHandling(bool closeFD, std::string msg);
		void	_addServerSocketToPFDs();
		int		_bindSocket();
		void	_setupSocket();		//add in all the socket
		void	_handlePollEvents();



		/* Socket-related members */
		int			_sockfd;
		vecPFD		_pollfdsVec;
		int			_pollStart;


};
#endif
