#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "Server.hpp"
#include "Client.hpp"
#include "Definitions.hpp"

class Channel
{
	private:
		std::string	_name;
		std::string	_topic;
		std::string	_key;
		int			_userLimit;
		bool		_inviteOnly;
		bool		_topicRestricted;
		std::set<int> _members; // Holds the fds to the Client objects
		std::set<int> _operators;
		std::set<int> _invited; // Invites are still valid even if nicknames change

		
	public:
		Channel(const std::string& name);
		~Channel();
};

#endif