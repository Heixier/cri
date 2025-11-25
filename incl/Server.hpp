/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 15:11:14 by mintan            #+#    #+#             */
/*   Updated: 2025/11/25 11:44:07 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_H
# define SERVER_H

#include "Definitions.hpp"
#include "Client.hpp"


/* Forward declaration to avoid circular include */
class Client;

class Server
{
	public:
		Server(int port, std::string password);
		~Server();

	/* Type Definitions - Alias */
	typedef	std::vector<struct pollfd>				vecPFD;
	typedef	std::vector<struct pollfd>::iterator	itVecPFD;
	typedef	std::map<int, Client>					mapCli;
	typedef	std::map<int, Client>::iterator			itMapCli;
	typedef	std::vector<itVecPFD>					vecItVecPFD;

	private:
		/* Unused OCF */	//reconsider if we want to implement later
		Server();
		Server(Server const &src);
		Server		operator=(Server const &src);


		/* Socket-setup functions */
		void		_socketSetupErrHandling(std::string msg);
		void		_addSocketToPFDs(int FD, short events);
		void		_checkClientSend(itVecPFD itPFD, itMapCli itCli);
		int			_bindSocket();
		void		_setupSocket();		//add in all the socket
		void		_handlePollEvents();
		void		_acceptClients();
		void		_closeClientConn(itVecPFD &cli);


		/* Client-related functions */


		/* Clean up functions */
		void	_closeSocks();


		/* Input arguments */
		int			_port;
		std::string	_password;


		/* Server members */
		int			_sockfd;
		vecPFD		_pollfdsVec;
		mapCli		_clients;


};
#endif
