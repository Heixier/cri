#include "../incl/Client.hpp"

/* Constructors and Destructor */
// Client::Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz):
// 	_sockfd(sockFD), _cliAddr(cliAddr), _cliAddrSz(cliAddrSz), _bufferRecv(""),
// 	_bufferSend("")
// {
// 	std::cout << "Creating client with FD: " << sockFD << std::endl;
// 	return;
// }

Client::Client(const dummyClient& dummy):
	_capReady(true),
	_registered(false),
	_sockfd(dummy.fd),
	_cliAddr(dummy.addr),
	_cliAddrSz(dummy.addrSz),
	_bufferRecv(""),
	_bufferCmd(""),
	_bufferSend(""),
	_placeholderNick("*"),
	_ipAddr(inet_ntoa(_cliAddr.sin_addr)),
	_alive(true)
{
	// std::cout << GREEN << "Client [" << getIPAddr() << "] at fd " << _sockfd << " has been created\n" << END;
}

Client::~Client()
{
	// std::cerr << YELLOW << "Client [" << getNickMask() << "] at fd " << _sockfd << " has been destroyed\n" << END;
}

/* Setters */
void	Client::setSockfd(int fd)
{
	this->_sockfd = fd;
}

void	Client::setPassword(const std::string& password) { _password = password; }
void	Client::setUsername(const std::string& username, const std::string& realname)
{
	_username = "~" + username.substr(0, USERLEN);
	_realname = realname;
}
void	Client::setNickname(const std::string& nickname) { _nickname = nickname; }
void	Client::setNickMask() { _nickMask = _nickname + '!' + _username + '@' + getIPAddr(); }
void	Client::setRegistered() { setNickMask(), _registered = true; }
void	Client::setCapReadyState(bool state) { _capReady = state; }

/* Description: Receives message, clean up the message, and append to _bufferRecv */
ssize_t	Client::recvMsg()
{
	char		buf[CLIENT_BUFFSZ];
	std::string	msg;
	ssize_t		bRead;

	bRead = recv(this->_sockfd, buf, CLIENT_BUFFSZ, MSG_DONTWAIT);

	if (bRead == -1 && (errno == EAGAIN || errno == EWOULDBLOCK))
		return (-2); // Dodge the -1 check in Server
	else if (bRead > 0)
	{
		msg = std::string(buf, bRead);

		std::cout << ORANGE << "RECV[" << END "fd " << _sockfd << ORANGE << "] << ("
		<< END << bRead << " bytes" << ORANGE << "): \""
		<< GREY << msg << ORANGE << "\"\r\n" << END;

		this->_bufferRecv.append(msg);
	}
	return (bRead);
}

/* Description: Sends message, and clear out send bytes from _bufferSend */
ssize_t	Client::sendMsg()
{
	const char	*buf;
	ssize_t		bSent;

	buf = this->_bufferSend.data();
	bSent = send(this->_sockfd, buf, this->_bufferSend.size(), 0);
	if (bSent == -1 && (errno == EAGAIN || errno == EWOULDBLOCK))
		return (0); // No bytes sent, but can try again
	if (bSent > 0)
	{
		std::cout << ICE_BLUE << "SEND[" << END << "fd " << _sockfd << ICE_BLUE << "] >> ("
		<< END << bSent << '/' << _bufferSend.size() << " bytes" << ICE_BLUE << "): \"" <<
		GREY << _bufferSend.substr(0, bSent) << ICE_BLUE << "\"\n" << END;
	
		this->_bufferSend = this->_bufferSend.substr(bSent, this->_bufferSend.size() - bSent);
	}
	return (bSent);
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

size_t		Client::getBufferSendSz()	const
{
	return (this->_bufferSend.size());
}

const std::string& Client::getBufferCmd() const { return (_bufferCmd); }
const std::string& Client::getBufferSend() const { return (_bufferSend); }
const std::string& Client::getNickname() const { return ( _nickname.empty() ? _placeholderNick : _nickname); }
const std::string& Client::getUsername() const { return (_username); }
const std::string& Client::getRealName() const { return (_realname); }
const std::string& Client::getPassword() const { return (_password); }
const std::string& Client::getIPAddr() const { return (_ipAddr); }
const std::string& Client::getNickMask() const { return (_nickMask); }

int Client::getSockfd() const { return (_sockfd); }

bool Client::isCapReady() const { return (_capReady); }
bool Client::isRegistered() const { return (_registered); }
bool Client::hasPassword() const { return (!_password.empty());}
bool Client::hasUsername() const { return (!_username.empty()); }
bool Client::hasNickname() const { return (!_nickname.empty()); }
void Client::addToSendBuffer(const std::string& message) { _bufferSend += message + "\r\n"; }
void Client::resetRegistration() { _username.clear(), _nickname.clear(); }
void Client::die() { _alive = false; }
bool Client::isAlive() const { return (_alive); }

void	Client::printBuffRecv()	const
{
	if (this->_bufferRecv.empty())
	{
		std::cout << "Nothing in buffer recv " << std::endl;
		return;
	}
	// std::cout << "bufferRecv contents: ";
	for (size_t i = 0; i < this->_bufferRecv.size(); ++i)
	{
		if (this->_bufferRecv.c_str()[i] == '\r')
			std::cout << "\\r";
		else if (this->_bufferRecv.c_str()[i] == '\n')
			std::cout << "\\n";
		std::cout << this->_bufferRecv.c_str()[i];
	}
	std::cout << std::endl;
}

/* Description: extracts the up to the first /r/n from the _bufferRecv and
   adds it into bufferCmd. Clears the extracted command from _bufferRecv after
*/

size_t	Client::extractCmdFrmBufRecv()
{
	size_t	found;

	found = this->_bufferRecv.find(CMDSEPARATOR, 0);
	if (found != this->_bufferRecv.npos)
	{
		this->_bufferCmd = this->_bufferRecv.substr(0, found + 2);
		if (this->_bufferRecv.size() > found + 3)
			this->_bufferRecv = this->_bufferRecv.substr(found + 2);
		else
			this->_bufferRecv.clear();
		if (this->_bufferCmd.size() == 2)
		{
			this->_bufferCmd.clear();
			return (1);
		}
		// std::cout << "_bufferCmd: " << this->_bufferCmd << std::endl;
		// std::cout << "_bufferRecv: " << this->_bufferRecv << std::endl;
		// std::cout << "_bufferCmdSize: " << this->_bufferCmd.size() << std::endl;
		// std::cout << "_bufferRecvSize: " << this->_bufferRecv.size() << std::endl;
	}
	return (this->_bufferCmd.size());
}

void	Client::clearBuffCmd()
{
	this->_bufferCmd.clear();
}
