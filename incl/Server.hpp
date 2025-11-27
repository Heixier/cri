#ifndef SERVER_H
# define SERVER_H

#include "Definitions.hpp"
#include "Client.hpp"
#include "Numerics.hpp"
#include "Commands.hpp"
#include "Channel.hpp"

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
		void		_setupSocket();
		void		_handlePollEvents();
		void		_acceptClients();

		/* Clean up functions */
		void		_closeClientConn(itVecPFD &cli);
		void		_closeSocks();

		/* Input arguments */
		int			_port;
		std::string	_password;

		/* Server members */
		int			_sockfd;
		vecPFD		_pollfdsVec;
		mapCli		_clients;
		Commands	_commands;
		Numerics	_numerics;
		std::map<std::string, Channel> _channels; // typedef?
};
#endif
