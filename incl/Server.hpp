#ifndef SERVER_HPP
# define SERVER_HPP

#include "Definitions.hpp"
#include "Client.hpp"
#include "Numerics.hpp"
#include "Commands.hpp"

/* Type Definitions - Alias */
typedef	std::vector<struct pollfd>							vecPFD;
typedef	std::vector<struct pollfd>::iterator				itVecPFD;
typedef	std::map<int, Client>								mapCli;
typedef	std::map<int, Client>::iterator						itMapCli;
typedef	std::map<int, Client>::const_iterator				itMapCliConst;
typedef	std::vector<itVecPFD>								vecItVecPFD;
typedef	std::map<std::string, Channel>						mapChan;
typedef	std::map<std::string, Channel>::iterator			itMapChan;
typedef	std::map<std::string, Channel>::const_iterator		itMapChanConst;


/* Forward declaration to avoid circular include */
class Client;
class Channel;
class Server
{
	public:
		//static member to access this instance of the server during shutdown
		static Server* 		instance;

		Server(int port, std::string password);
		~Server();

		// Getters
		Client&				getClient(int fd); // This will THROW AN EXCEPTION if there's no client
		Client&				getClient(const std::string& nickname); // This will THROW AN EXCEPTION if there's no client
		Channel&			getChannel(const std::string& name);
		Channel&			getOrCreateChannel(const std::string& name, int clientFd);

		size_t				getUserCount() const;
		const std::string	getTimeCreated() const;

		// Utility
		bool				verifyPassword(Client& client);
		bool				isChannel(const std::string& name) const;
		bool				isClient(int fd) const;
		bool				isClient(const std::string& nickname) const;
		bool				caseInsensitiveCompare(const std::string& first, const std::string& second) const;
		void				broadcastToPeers(const Client& client, const std::string &msg); // Broadcast message to all other clients in shared channels
		void				removeClientFromChannels(const Client &client, const std::string &msg);
		void				shutdown();


	private:
		/* Unused OCF */	//reconsider if we want to implement later
		// Server();
		// Server(Server const &src);
		// Server		operator=(Server const &src);

		/* Socket-setup functions */
		void				_socketSetupErrHandling(std::string msg);
		void				_addSocketToPFDs(int FD, short events);
		void				_checkClientSend(itVecPFD itPFD, itMapCli itCli);
		int					_bindSocket();
		void				_setupSocket();
		void				_handlePollEvents();
		void				_acceptClients();

		/* Clean up functions */
		void				_closeClientConn(itVecPFD &cli);
		void				_closeSocks();

		/* Input arguments */
		int					_port;
		std::string			_password;

		/* Server members */
		int					_sockfd;
		std::time_t			_timeCreated;
		vecPFD				_pollfdsVec;
		mapCli				_clients;
		Numerics			_numerics;
		Commands			_commands;
		mapChan				_channels; // <name> <Channel>
};
#endif
