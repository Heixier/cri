#include "../incl/Client.hpp"

/* Constructors and Destructor */
// Client::Client(int sockFD, const struct sockaddr_in &cliAddr, socklen_t cliAddrSz):
// 	_sockfd(sockFD), _cliAddr(cliAddr), _cliAddrSz(cliAddrSz), _bufferRecv(""),
// 	_bufferSend("")
// {
// 	std::cout << "Creating client with FD: " << sockFD << std::endl;
// 	return;
// }

Client::Client(const std::string &password, const dummyClient& dummy):
	_serverPassword(password),
	_registered(false),
	_sockfd(dummy.fd),
	_cliAddr(dummy.addr),
	_cliAddrSz(dummy.addrSz),
	_placeholderNick("*"),
	_alive(true)
{
	_ipAddr = inet_ntoa(_cliAddr.sin_addr);
}

Client::~Client()
{
	std::cout << "Destroying client with fd: " << this->_sockfd << std::endl;
	return;
}

/* Setters */
void	Client::setSockfd(int fd)
{
	this->_sockfd = fd;
}

void	Client::setPassword(const std::string& password) { _password = password; }
void	Client::setUsername(const std::string& username, const std::string& realname) { _username = '~' + username.substr(0, 9), _realname = realname; }
void	Client::setNickname(const std::string& nickname) { _nickname = nickname; }


/* Description: Receives message, clean up the message, and append to _bufferRecv */
int	Client::recvMsg()
{
	char		buf[CLIENT_BUFFSZ];
	std::string	msg;
	int			bRead;

	bRead = recv(this->_sockfd, buf,sizeof(buf), MSG_DONTWAIT);
	if (bRead > 0)
	{
		msg = std::string(buf).substr(0, bRead);
		this->_bufferRecv.append(msg);
		std::cout << "this->_buffer: " << this->_bufferRecv << std::endl;
	}
	return (bRead);
}

/* Description: Sends message, and clear out send bytes from _bufferSend */
int	Client::sendMsg()
{
	const char	*buf;
	size_t		bSent;

	buf = this->_bufferSend.data();
	bSent = send(this->_sockfd, buf, sizeof(buf), 0); //double check if we need to use any flags for the send() later // RZ: no need if fcntl was used for nonblock
	this->_bufferSend = this->_bufferSend.substr(bSent, this->_bufferSend.size() - bSent);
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

const std::string& Client::getNickname() const { return (_nickname.empty() ? _placeholderNick : _nickname); }
const std::string& Client::getUsername() const { return (_username); }
const std::string& Client::getIPAddr() const { return (_ipAddr); }
const std::string& Client::getFullUserInfo() const { return (_fullUserInfo); }

int Client::getSockfd() const { return (_sockfd); }

bool Client::verifyPassword()
{
	if (_password == _serverPassword)
	{
		_fullUserInfo = _nickname + '!' + _username + '@' + getIPAddr(); // note to self go find out what the exclamation mark is for
		_registered = true;
		return (true);
	}
	else
		return (false);
}

bool Client::isRegistered() const { return (_registered); }
bool Client::hasPassword() const { return (!_password.empty());}
void Client::addToSendBuffer(const std::string& message) { _bufferSend += message; }
void Client::resetRegistration() { _username.clear(), _nickname.clear(); }

void Client::die() { _alive = false; }
bool Client::isDead() const { return (_alive); }