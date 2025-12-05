#ifndef CLIENT_HPP
# define CLIENT_HPP

#include "Definitions.hpp"

/* Type Definitions - Alias */
typedef	std::vector<std::string>			vecChan;
typedef	std::vector<std::string>::iterator	itVecChan;


class Client
{
	public:
		// Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz); // OUTDATED
		Client(const dummyClient& dummy); // Will store a server reference only if absolutely necessary

		~Client();
		//copy constructor for adding a new client in server accept

		/* Setters */
		void				setSockfd(int fd);
		int					recvMsg();
		int					sendMsg();

		void				setPassword(const std::string& password);
		void				setUsername(const std::string& username, const std::string& realname);
		void				setNickname(const std::string& nickname);
		void				setNickMask();
		void				setRegistered();
		void				addMyChan(std::string name);

		/* Getters */
		struct sockaddr_in*	getCliAddr();
		socklen_t*			getCliAddrSz();
		size_t				getBufferSendSz()	const;
		int					getSockfd()	const;
		const std::string&	getBufferCmd()	const;
		const std::string&	getBufferSend()	const;

		const std::string&	getNickname() const;
		const std::string&	getUsername() const;
		const std::string&	getPassword() const;
		const std::string&	getIPAddr() const;
		const std::string&	getNickMask() const; // <nick>!<user>@<ipaddr>
		vecChan&			getChan();

		/* Utility */
		bool				isRegistered() const;
		bool				hasPassword() const;
		bool				hasUsername() const;
		bool				hasNickname() const;
		void				addToSendBuffer(const std::string& message);
		void				resetRegistration();
		void				die();
		bool				isAlive() const;
		void				printBuffRecv()	const;
		size_t				extractCmdFrmBufRecv();
		void				clearBuffCmd();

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
		std::string			_bufferCmd;
		std::string			_bufferSend;
		std::string			_bufferDie;
		std::string			_password;
		std::string			_username;
		std::string			_realname;
		std::string			_nickname;
		std::string			_placeholderNick;
		std::string			_ipAddr;
		std::string			_nickMask;
		bool				_alive;
		vecChan				_myChan;
};





#endif
