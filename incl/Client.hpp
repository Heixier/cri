#ifndef CLIENT_HPP
# define CLIENT_HPP

#include "Server.hpp"
#include "Definitions.hpp"

class Client
{
	public:
		// Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz); // OUTDATED
		Client(const std::string& password, const dummyClient& dummy); // Will store a server reference only if absolutely necessary
		bool				verifyPassword();

		~Client();
		//copy constructor for adding a new client in server accept

		/* Setters */
		void				setSockfd(int fd);
		int					recvMsg();
		int					sendMsg();

		void				setPassword(const std::string& password);
		void				setUsername(const std::string& username, const std::string& realname);
		void				setNickname(const std::string& nickname);

		/* Getters */
		struct sockaddr_in*	getCliAddr();
		socklen_t*			getCliAddrSz();
		size_t				getBufferSendSz()	const;
		int					getSockfd() const;

		bool				isRegistered() const;
		bool				hasPassword() const;

		const std::string&	getNickname() const;
		const std::string&	getUsername() const;

	private:
		std::string			_serverPassword;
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
