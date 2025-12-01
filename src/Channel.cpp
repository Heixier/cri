#include "../incl/Channel.hpp"

bool Channel::isFull() const { return (_members.size() >= _userLimit); }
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

	// Broadcast join message and send channel info messages to client
}

void Channel::broadcast(const std::string &message, int source)
{
	std::set<int>::iterator it;
	
	for (it = _members.begin(); it != _members.end(); ++it)
	{
		if (*it != source)
			send(*it, message.c_str(), message.size(), 0);
	}
}

Channel::Channel(Server& server, Numerics& numerics,
	const std::string& name,
	int ownerFd): _server(server),
	_numerics(numerics),
	_name(name)
{
	// Make creator chanop
	_members.insert(ownerFd);
	_operators.insert(ownerFd);
	_key.clear();
	_topic.clear();

	_userLimitSet = false;
	_inviteOnly = false;
	_topicRestricted = false;
	_passwordRequired = false;
}

Channel::~Channel() { }