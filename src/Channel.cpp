#include "../incl/Channel.hpp"

Channel::Channel(Server& server, Numerics& numerics,
	const std::string& name,
	int ownerFd):
	_server(server),
	_numerics(numerics),
	_name(name),
	_creationTime(std::time(0)),
	_topicCreatedTime(0),
	_modeStr("+"),
	_inviteOnly(false),
	_topicRestricted(false),
	_key(""),
	_userLimit(0)
{
	// Make creator chanop DO NOT ADD AS MEMBER YET
	_operators.insert(ownerFd);
	std::cout << "Channel has been constructed: " << _name << "\n";
}

bool Channel::isFull() const { return ( isUserLimitSet() && (_members.size() >= _userLimit)); }
bool Channel::isEmpty() const { return (_members.empty()); }

bool Channel::isMember(int fd) const { return (_members.find(fd) != _members.end()); }
bool Channel::isOperator(int fd) const { return (_operators.find(fd) != _operators.end()); }
bool Channel::isInvited(int fd) const { return (_invited.find(fd) != _invited.end()); }

bool Channel::isMember(const std::string& name) const
{
	if (!_server.isClient(name))
		return (false);
	for (std::set<int>::const_iterator it = _members.begin(); it != _members.end(); ++it)
	{
		if (_server.caseInsensitiveCompare(_server.getClient(*it).getNickname(), name))
			return (true);
	}
	return (false);
}

bool Channel::isOperator(const std::string& name) const
{
	if (!_server.isClient(name))
		return (false);
	for (std::set<int>::const_iterator it = _operators.begin(); it != _operators.end(); ++it)
	{
		if (_server.caseInsensitiveCompare(_server.getClient(*it).getNickname(), name))
			return (true);
	}
	return (false);
}

bool Channel::isInvited(const std::string& name) const
{
	if (!_server.isClient(name))
		return (false);
	for (std::set<int>::const_iterator it = _invited.begin(); it != _invited.end(); ++it)
	{
		if (_server.caseInsensitiveCompare(_server.getClient(*it).getNickname(), name))
			return (true);
	}
	return (false);
}

bool Channel::isUserLimitSet() const {return (_userLimit != 0); }
bool Channel::isInviteOnly() const {return (_inviteOnly); }
bool Channel::isTopicRestricted() const {return (_topicRestricted); }
bool Channel::isKeyRequired() const {return (!_key.empty()); }

const std::string Channel::getName() const { return (_name); }
const std::string Channel::getModeStr() const { return (_modeStr); }

const std::set<int> Channel::getMembers() const { return (_members); }

std::time_t Channel::getCreationTime() const { return (_creationTime); }

bool Channel::topicSet() const { return (!_topic.empty()); }

/* JOIN error priority (based on liberachat)
1. Channel Key
2. Channel limit
3. Invite only (bypasses limit but not key)
*/
void Channel::memberJoin(int clientFd, const std::string& key)
{
	std::ostringstream response;
	Client& client= _server.getClient(clientFd);
	const std::string clientNick = client.getNickname();

	if (!_key.empty() && key != _key) // ERR_BADCHANNELKEY
	{
		response << clientNick << ' ' << _name;
		_numerics.respond(clientFd, 475, response.str());
		return;
	}
	if (isFull() && !isInvited(clientFd)) // ERR_CHANNELISFULL
	{
		response << clientNick << ' ' << _name;
		_numerics.respond(clientFd, 471, response.str());
		return;
	}
	if (isInviteOnly() && !isInvited(clientFd)) // ERR_INVITEONLYCHAN	
	{
		response << clientNick << ' ' << _name;
		_numerics.respond(clientFd, 473, response.str());
		return;
	}
	_members.insert(clientFd); // std::set will ignore if already added

	// JOIN message broadcast
	response << ':' << _server.getClient(clientFd).getNickMask() << " JOIN " << _name;
	broadcast(response.str());

	// TOPIC 332 and 333 if topic exists, else ignore
	if (topicSet())
	{
		response.str("");
		response << "332 " << clientNick << ' ' << _name << " :" << _topic;
		_numerics.respond(clientFd, response.str());
	
		response.str(""); // clear
		response << "333 " << clientNick << ' ' << _name << ' ' << _topicCreator << ' ' << _topicCreatedTime;
		_numerics.respond(clientFd, response.str());
	}

	// /NAMES
	showNames(clientFd);
}

// 353 RPL_NAMRPLY and 366 RPL_ENDOFNAMES
void Channel::showNames(int clientFd) const
{
	std::ostringstream response;
	size_t overhead = strlen(SERVER_PREPEND);

	response << "353 " << _server.getClient(clientFd).getNickname() << " = " << _name << " :";
	for (std::set<int>::iterator it = _members.begin(); it != _members.end(); ++it)
	{
		const std::string nameToAdd = getNicknameWithRole(*it);
		if (response.str().size() + overhead + nameToAdd.size() > MSG_MAX_LEN)
		{
			_numerics.respond(clientFd, response.str());
			response.str("");
			response << "353 " << _server.getClient(clientFd).getNickname() << " = " << _name << " :";
		}
		response << nameToAdd << ' ';
	}
	if (!response.str().empty())
		_numerics.respond(clientFd, response.str());

	response.str("");
	response << _server.getClient(clientFd).getNickname() << ' ' << _name;
	_numerics.respond(clientFd, 366, response.str());
}

void Channel::showTopic(int clientFd) const
{
	std::ostringstream response;
	const std::string clientNick = _server.getClient(clientFd).getNickname();

	response << _server.getClient(clientFd).getNickname() << ' ' << _name;
	if (!topicSet())
	{
		_numerics.respond(clientFd, 331, response.str());
		return;
	}
	response.str("");
	response << "332 " << clientNick << ' ' << _name << " :" << _topic;
	_numerics.respond(clientFd, response.str());

	response.str(""); // clear
	response << "333 " << clientNick << ' ' << _name << ' ' << _topicCreator << ' ' << _topicCreatedTime;
	_numerics.respond(clientFd, response.str());
}

void Channel::changeTopic(int clientFd, const std::string& channelName, const std::string& topic)
{
	std::ostringstream response;

	Client& author = _server.getClient(clientFd);
	if (!isMember(clientFd)) // Not on Channel
	{
		response << author.getNickname() << ' ' << _name;
		_numerics.respond(clientFd, 442, response.str());
		return;
	}
	if (isTopicRestricted() && !isOperator(clientFd))
	{
		response << author.getNickname() << ' ' << _name;
		_numerics.respond(clientFd, 482, response.str());
		return;
	}
	if (topic.empty())
		_topic.clear();
	else
		_topic = topic;
	_topicCreator = author.getNickMask();
	_topicCreatedTime = std::time(0);

	response << ':' << _topicCreator << " TOPIC " << channelName << " :" << _topic;
	broadcast(response.str());
}

// Does invite list persist between +i and -i modes? YES (so don't clear)
// All error checks should have been made before this function is called
void Channel::inviteClient(Client& inviter, const std::string& invitee)
{
	std::ostringstream invitation;
	std::ostringstream acknowledgement;

	Client& invitedClient = _server.getClient(invitee);

	_invited.insert(invitedClient.getSockfd());
	invitation << ':' << inviter.getNickMask() << " INVITE " << invitee << " :" << _name; 
	invitedClient.addToSendBuffer(invitation.str());

	acknowledgement << "341 " <<  inviter.getNickname() << ' ' << invitee <<  ' ' << _name;
	_numerics.respond(inviter.getSockfd(), acknowledgement.str());
}

void Channel::opClient(int clientFd) {_operators.insert(clientFd); }
void Channel::unOpClient(int clientFd) {_operators.erase(clientFd); }

// Erase a client from the Channel, use for PART and QUIT, or client.die()
void Channel::eraseClient(int clientFd)
{
	_members.erase(clientFd);
	_operators.erase(clientFd);
	_invited.erase(clientFd);
}

void Channel::setKey(const std::string& key) { _key = key; }
void Channel::setUserLimit(int limit) { _userLimit = limit; }
void Channel::setInviteOnly(bool option) { _inviteOnly = option; }
void Channel::setTopicRestricted(bool option) { _topicRestricted = option; }

void Channel::broadcast(const std::string &msg)
{
	for (std::set<int>::iterator it = _members.begin(); it != _members.end(); ++it)
		_server.getClient(*it).addToSendBuffer(msg);
}

void Channel::broadcast(const std::string &msg, int blacklistedFd)
{
	for (std::set<int>::iterator it = _members.begin(); it != _members.end(); ++it)
	{
		Client& client = _server.getClient(*it);
		if (client.getSockfd() != blacklistedFd)
			client.addToSendBuffer(msg);
	}
}

// Prepend '@' if operator
const std::string Channel::getNicknameWithRole(int clientFd) const
{
	return (isOperator(clientFd) ? "@" + _server.getClient(clientFd).getNickname() :
	_server.getClient(clientFd).getNickname());
}

Channel::~Channel() { }
