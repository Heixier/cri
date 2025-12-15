#include "../incl/Server.hpp"
#include "../incl/Client.hpp"
#include "../incl/Commands.hpp"
#include "../incl/Channel.hpp"

Server* Server::instance = NULL;

/* Constructors and Destructor */
Server::Server(int port, std::string password):
	_port(port),
	_password(password),
	_sockfd(-1),
	_numerics(*this),
	_commands(*this, _numerics)
{
	Server::instance = this;
	_timeCreated = std::time(0);
	this->_setupSocket();
	this->_handlePollEvents();
}

Server::~Server()
{
	// std::cout << "Destroying server obj" << std::endl;
	this->_closeSocks();
}

/* Socket-setup functions */
void	Server::_socketSetupErrHandling(std::string msg)
{
	if (this->_sockfd != -1)
		close(this->_sockfd);
	throw (std::runtime_error(msg));
}

/* Description: Sets up the socket for listening and starts polling
*/
void	Server::_setupSocket()
{
	int	yesOption;

	this->_sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (this->_sockfd == -1)
		this->_socketSetupErrHandling(ERR_SOCKCREATEFAILED + \
		std::string(std::strerror(errno)));

	// Allows a port to be reused quickly if even if it is in TIME_WAIT
	yesOption = 1;
	if (setsockopt(this->_sockfd, SOL_SOCKET, SO_REUSEADDR, &yesOption,\
	sizeof(yesOption)) == -1)
		this->_socketSetupErrHandling(ERR_SOCKOPTFAILED +
		std::string(std::strerror(errno)));

	if (this->_bindSocket() == -1)
		this->_socketSetupErrHandling(ERR_SOCKBINDFAILED + \
		std::string(std::strerror(errno)));

	if (listen(this->_sockfd, SOMAXCONN) == -1)
		this->_socketSetupErrHandling(ERR_SOCKLISTENFAILED + \
		std::string(std::strerror(errno)));

	//set socket as non-blocking -> To check after tryig out accept()
	if (fcntl(this->_sockfd, F_SETFL, O_NONBLOCK) == -1)
		this->_socketSetupErrHandling(ERR_SOCKSETNONBLOCKFAILED + \
		std::string(std::strerror(errno)));

	this->_addSocketToPFDs(this->_sockfd, POLLIN);
}

/* Description: binds the created listening socket to an address. The struct
   is declared locally because if bind() succeeds, the kernel would have copied
   the address information internally
*/
int	Server::_bindSocket()
{
	struct sockaddr_in	servAddr;

	memset(&servAddr, 0, sizeof(servAddr));
	servAddr.sin_family = AF_INET;
	servAddr.sin_port = htons(this->_port);
	servAddr.sin_addr.s_addr = INADDR_ANY;
	return (bind(this->_sockfd, (const struct sockaddr*)&servAddr,\
	sizeof(servAddr)));
}

/* Description: adds a pollfd object to a vector of poll fds. Used at the
   start to add the server listening socket FD. Subsequently used to add the
   client FD when accepting a new connection
*/
void	Server::_addSocketToPFDs(int FD, short events)
{
	struct	pollfd	serverPFD = {};

	serverPFD.fd = FD;
	serverPFD.events = events;
	this->_pollfdsVec.push_back(serverPFD);
}

/* Description: checks if the client has something in the _bufferSend and
   update the events to look for POLLOUT as well
*/
void	Server::_checkClientSend(itVecPFD itPFD, itMapCli itCli)
{
	if (itCli->second.getBufferSendSz() > 0)
		itPFD->events |= POLLOUT;
	if (itCli->second.getBufferSendSz() == 0)
		itPFD->events &= ~POLLOUT;
}

/* Description: Loops through pollfdsVec to check if there are any activities:
	- Server listening socket: check if there are new connections
	- For each connected client:
		-> check if there are messages to send to the client
		-> check if there are messages to read from the client
		-> parse commands from the client
	- Remove clients that have dropped their connections
*/
void	Server::_handlePollEvents()
{
	itMapCli		itCli;
	ssize_t			readRes = 0;
	ssize_t			sendRes = 0;
	vecItVecPFD		cliRemove;

	while (!g_term)
	{
		for (itVecPFD it = this->_pollfdsVec.begin() + 1; it != this->_pollfdsVec.end(); ++it)
		{
			itCli = this ->_clients.find(it -> fd);
			if (itCli != this -> _clients.end()) //checks if there's smth to be sent back to the client
				this -> _checkClientSend(it, itCli);
		}

		if (poll(this->_pollfdsVec.data(), this->_pollfdsVec.size(), -1) == -1)
			this->_socketSetupErrHandling(ERR_POLLFAILED + \
			std::string(std::strerror(errno)));

		//check if there's any pending connections on the listening socket first before looping
		if (this->_pollfdsVec[0].revents & POLLIN)
			this->_acceptClients();

		// Add a for loop for the POLLFDs vec after the listening port -> start from index 1
		for (itVecPFD it = this->_pollfdsVec.begin() + 1; it != this->_pollfdsVec.end(); ++it)
		{
			itCli = this->_clients.find(it->fd);
			if (itCli == this -> _clients.end())
				continue; // prevent crash in case of extreme edge case
			if (it->revents & POLLIN)
			{
				readRes = itCli->second.recvMsg();
				if (readRes == 0)
				{
					std::string	quit(DEFAULT_SIGTERMQUIT);
					quit += DEFAULT_QUITMSG;
					this->_commands.selectCommand(quit, itCli->second);
				}
				else if (readRes == -1) // connection reset by peer
				{
					std::string	quit(DEFAULT_SIGTERMQUIT);
					quit += "Connection reset by peer";
					this->_commands.selectCommand(quit, itCli->second);
					itCli -> second.die();
					cliRemove.push_back(it);
					continue;
				}
			}

			//parsing all the inputs and settle all the outputs using the buffers on each of the client objects
			while(itCli->second.extractCmdFrmBufRecv())
			{
				this->_commands.selectCommand(itCli->second.getBufferCmd(), itCli->second);
				itCli->second.clearBuffCmd();
			}


			//send things out to the client
			if ((it->revents & POLLOUT) && itCli->second.getBufferSendSz() > 0)
			{
				// std::cout << "Sending message to client with FD: " << it->fd << std::endl;
				sendRes = itCli->second.sendMsg();
				if (sendRes == -1)
				{
					std::string	quit(DEFAULT_SIGTERMQUIT);
					quit += "Connection reset by peer";
					this->_commands.selectCommand(quit, itCli->second);
					itCli -> second.die();
					cliRemove.push_back(it);
					continue;
				}
				//need to clear from the bufferSend after the sending. clear the bSend // RZ: still need?
			}
			// to handle other cases in the polling such as POLLHUP
			if (it->revents & (POLLHUP | POLLERR)) //
			{
				std::string	quit(DEFAULT_SIGTERMQUIT);
				quit += "Client Quit";
				this->_commands.selectCommand(quit, itCli->second);
				itCli -> second.die();
				cliRemove.push_back(it);
				continue;
				// std::cout << "POLLHUP on FD: " << it->fd << std::endl;
			}
			this->_checkClientSend(it, itCli);	//checks if everything is already sent out to the clients and remove POLLOUT from monitoring

			//After parsing commands from the client, check if there are any clients that should quit already and add them to the cliRemove
			if (!itCli->second.isAlive() && itCli->second.getBufferSendSz() == 0)
				cliRemove.push_back(it);
		}

		//remove all the clients whose connections are closed from the cliRem
		for (size_t i = cliRemove.size(); i != 0; --i)
			this->_closeClientConn(cliRemove[i - 1]);
		cliRemove.clear();

		//remove all the channels that have zero members
		for (itMapChan it = this->_channels.begin(); it != this->_channels.end();)
		{
			if (it->second.isEmpty())
			{
				itMapChan	itDeadChan = it;
				++it;
				this->_channels.erase(itDeadChan);
			}
			else
				++it;
		}
	}
}

/* Description: Loops through the listening queue until there are no new clients.
   Accepts a new client and creates a new Client object to add
   into the _clients map
*/
void	Server::_acceptClients()
{
	dummyClient dummy = {};
	dummy.addrSz = sizeof(dummy.addr); // So accept knows that it's the size of an ipv4 addr

	while (!g_term)	//signal
	{
		dummy.fd = accept(this -> _sockfd, (struct sockaddr *)&dummy.addr, &dummy.addrSz);

		if (dummy.fd >= 0)
		{
			this->_addSocketToPFDs(dummy.fd, POLLIN);
		 	this->_clients.insert(mapCli::value_type(dummy.fd, Client(dummy)));
			if (fcntl(dummy.fd, F_SETFL, O_NONBLOCK) == -1)
				this->_socketSetupErrHandling(ERR_SOCKSETNONBLOCKFAILED + \
				std::string(std::strerror(errno)));
			continue;
		}
		if (errno == EAGAIN || errno == EWOULDBLOCK)
		{
			//no more client connection request in the queue; go back to poll
			// delete (cli);
			break;
		}
		else
		{
			//real error; need to do some error handling
			// delete (cli);
			break;
		}
	}
}

/* Clean up functions */

/* Description: takes in an iterator of pollfdsVec coresponding to the client
   to be closed. Erase the client object from the map of clients, close the fd
   and remove the iterator from pollfdsVec
*/
void	Server::_closeClientConn(itVecPFD &cli)
{
	itMapCli	itMapRem;

	itMapRem = this->_clients.find(cli->fd);
	this->_clients.erase(itMapRem);
	close (cli->fd);
	this->_pollfdsVec.erase(cli);
}

/* Description: closes all the remaining fds on pollfdsVec
*/
void	Server::_closeSocks()
{
	for (itVecPFD it = this->_pollfdsVec.begin(); it != this->_pollfdsVec.end(); ++it)
		close(it->fd);
}

Client& Server::getClient(int fd)
{
	itMapCli clientIt = _clients.find(fd);
	if (clientIt != _clients.end())
		return (clientIt -> second);
	std::ostringstream oss;
	oss << "Server::getClient(): No client at fd " << fd << " | Use Server::isClient() before calling this function!\n";
	throw (std::runtime_error(oss.str())); // remember to catch
}

Client& Server::getClient(const std::string& nickname)
{
	for (itMapCli it = _clients.begin(); it != _clients.end(); ++it)
	{
		if (caseInsensitiveCompare(it -> second.getNickname(), nickname))
			return (it -> second);
	}
	std::ostringstream oss;
	oss << "Server::getClient(): No client with nickname: " << nickname << " | Use Server::isClient() before calling this function!\n";
	throw (std::runtime_error(oss.str()));
}

Channel& Server::getChannel(const std::string& name)
{
	const std::string truncated = name.substr(0, CHANNELLEN);
	for (std::map<std::string, Channel>::iterator it = _channels.begin(); it != _channels.end(); ++it)
	{
		if (caseInsensitiveCompare(truncated, it->first))
			return (it -> second);
	}
	throw (std::runtime_error("Invalid channel requested")); // Best way I could think of >_<
}

Channel& Server::getOrCreateChannel(const std::string& name, int clientFd)
{
	const std::string truncated = name.substr(0, CHANNELLEN);
	std::map<std::string, Channel>::iterator channelIterator;
	for (channelIterator = _channels.begin(); channelIterator != _channels.end(); ++channelIterator)
	{
		if (caseInsensitiveCompare(channelIterator -> second.getName(), truncated))
		{
			return (channelIterator -> second);
		}
	}
	channelIterator = _channels.insert(std::make_pair(truncated, Channel(*this, _numerics, truncated, clientFd))).first; // std::map::insert returns a std::pair<it, bool>
	return (channelIterator -> second);
}

const std::string Server::getTimeCreated() const
{
	std::string timestr = ctime(&_timeCreated);
	return (timestr.substr(0, timestr.size() - 1)); // Remove the \n
}

size_t Server::getUserCount() const { return (_clients.size()); }
bool Server::verifyPassword(Client& client) { return (client.getPassword() == _password); }
bool Server::isChannel(const std::string& name) const
{
	for (std::map<std::string, Channel>::const_iterator it = _channels.begin(); it != _channels.end(); ++it)
	{
		if (caseInsensitiveCompare(it -> first, name))
			return (true);
	}
	return (false);
}

bool Server::isClient(int fd) const { return (_clients.find(fd) != _clients.end()); }
bool Server::isClient(const std::string& nickname) const
{
	for (itMapCliConst it = _clients.begin(); it != _clients.end(); ++it)
	{
		if (caseInsensitiveCompare(it -> second.getNickname(), nickname))
			return (true);
	}
	return (false);
}

// Returns true if the two strings are the same
bool Server::caseInsensitiveCompare(const std::string& first, const std::string& second) const
{
	if (first.size() != second.size())
		return (false);
	for (size_t i = 0; i < first.size(); ++i)
	{
		if (std::toupper(first[i]) != std::toupper(second[i]))
			return (false);
	}
	return (true);
}

void Server::broadcastToPeers(const Client& client, const std::string& msg)
{
	std::set<int> peers;
	for (std::map<std::string, Channel>::iterator chanIt = _channels.begin(); chanIt != _channels.end(); ++chanIt)
	{
		if (chanIt -> second.isMember(client.getSockfd()))
		{
			const std::set<int> channelMembers = chanIt -> second.getMembers();
			peers.insert(channelMembers.begin(), channelMembers.end());
		}
	}

	std::set<int>::iterator peersIt;
	for (std::set<int>::iterator peersIt = peers.begin(); peersIt != peers.end(); ++peersIt)
	{
		if (client.getSockfd() != *peersIt && isClient(*peersIt))
			getClient(*peersIt).addToSendBuffer(msg);
	}
}

void Server::removeClientFromChannels(const Client& client, const std::string &msg)
{
	broadcastToPeers(client, msg);
	for (std::map<std::string, Channel>::iterator it = _channels.begin(); it != _channels.end(); ++it)
		it -> second.eraseClient(client.getSockfd());
}

void Server::shutdown()
{
	for (itVecPFD i = this->_pollfdsVec.begin(); i != this->_pollfdsVec.end(); ++i)
		close(i->fd);
	this->_pollfdsVec.clear();
	this->_clients.clear();
	this->_channels.clear();
}
