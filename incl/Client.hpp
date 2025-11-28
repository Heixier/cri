#ifndef CLIENT_H
# define CLIENT_H

#include "Server.hpp"
#include "Definitions.hpp"

class Client
{
	public:
		Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz);
		Client(const dummyClient& dummy);
		~Client();
		//copy constructor for adding a new client in server accept

		/* Setters */
		void				setSockfd(int fd);
		int					recvMsg();
		void				attemptRegistration();
		int					sendMsg();

		/* Getters */
		struct sockaddr_in*	getCliAddr();
		socklen_t*			getCliAddrSz();
		bool				isRegistered();
		size_t				getBufferSendSz()	const;
		int					getSockfd() const;

		const std::string&	getNickname() const;

	private:
		bool				_registered;
		int					_sockfd;
		struct sockaddr_in	_cliAddr;
		socklen_t			_cliAddrSz;
		//add a buffer and getters and setters for this buffer
		//pobably add an append function also
		//probably have some sort of timer to check for timeout

		/* Members */

		std::string			_bufferRecv;
		std::string			_bufferSend;


		std::string			_password;
		std::string			_username;
		std::string			_realname;
		
		std::string			_nickname;
};





#endif
