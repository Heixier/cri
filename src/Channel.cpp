#include "../incl/Channel.hpp"

bool Channel::isFull() const { return (_members.size() >= _userLimit); }
bool Channel::isEmpty() const { return (_members.empty()); }
bool Channel::isInvited(int fd) const { return (_invited.find(fd) != _invited.end()); }

/* JOIN error priority (based on liberachat)
1. Channel Key
2. Channel limit
3. Invite only (bypasses limit but not key)
*/
void Channel::addMember(int clientFd, const std::string& key)
{
	std::ostringstream response;
	if (!_key.empty() && key != _key)
	{
		response << _server.getClient(clientFd).getNickname() << ' ' << _name;
		_numerics.respond(clientFd, 475, response.str());
		return;
	}
	if (isFull() && !isInvited(clientFd))
	{
		response << _server.getClient(clientFd).getNickname() << ' ' << _name;
		_numerics.respond(clientFd, 471, response.str());
		return;
	}
	if (_inviteOnly && !isInvited(clientFd)) // Not invited
	{
		response << _server.getClient(clientFd).getNickname() << ' ' << _name;
		_numerics.respond(clientFd, 473, response.str());
		return;
	}
	_members.insert(clientFd);

	// Broadcast join message to everyone, and send channel info messages to client TODO
}

void Channel::changeTopic(int clientFd, const std::string& topic)
{
	// NOT ON CHANNEL 442 ERR
	// ERR CHANOPRIVSNEEDED  482

	
}

// Does invite list persist between +i and -i modes?
void Channel::broadcast(const std::string &message)
{
	std::set<int>::iterator it;
	
	for (it = _members.begin(); it != _members.end(); ++it)
		_server.getClient(*it).addToSendBuffer(message.c_str());
}

Channel::Channel(Server& server, Numerics& numerics,
	const std::string& name,
	int ownerFd):
	_server(server),
	_numerics(numerics),
	_name(name)
{
	// Make creator chanop
	_members.insert(ownerFd);
	_operators.insert(ownerFd);

	_userLimitSet = false;
	_inviteOnly = false;
	_topicRestricted = false;
	_passwordRequired = false;
}

Channel::~Channel() { }