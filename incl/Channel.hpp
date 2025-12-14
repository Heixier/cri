#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "Server.hpp"
#include "Numerics.hpp"

class Channel
{
	public:
		bool isFull() const;
		bool isEmpty() const;

		bool isMember(int fd) const;
		bool isOperator(int fd) const;
		bool isInvited(int fd) const;

		bool isMember(const std::string& name) const;
		bool isOperator(const std::string& name) const;
		bool isInvited(const std::string& name) const;

		bool isUserLimitSet() const;
		bool isInviteOnly() const;
		bool isTopicRestricted() const;
		bool isKeyRequired() const;

		const std::string getName() const;
		const std::string getModeStr() const;

		const std::set<int> getMembers() const;

		std::time_t getCreationTime() const;

		bool topicSet() const;
		void showTopic(int clientFd) const;
		void changeTopic(int clientFd, const std::string& channelName, const std::string& topic);

		void showNames(int clientFd) const;

		void memberJoin(int clientFd, const std::string &key);
		void broadcast(const std::string& msg);	//for everyone when new user joins, part,mode change etc
		void broadcast(const std::string& msg, int blacklistedFd);	//for privmsg when you dont wanna talk to yourself

		void inviteClient(Client& inviter, const std::string& invitee);
		void opClient(int clientFd);
		void unOpClient(int clientFd);
		void eraseClient(int clientFd);

		void setKey(const std::string& key);
		void setUserLimit(int limit);
		void setInviteOnly(bool option);
		void setTopicRestricted(bool option);

		void ahoy(const std::string& msg);

		Channel(Server& server, Numerics& numerics, const std::string& name, int ownerFd);
		~Channel();

	private:
		Server&			_server; // Might not be necessary but we'll see; might need to use to get the Client object using the fd
		Numerics&		_numerics;
		std::string		_name;
		std::time_t		_creationTime;
		std::string		_topic;
		std::string 	_topicCreator; // Does not dynamically update
		std::time_t		_topicCreatedTime;
		std::string		_modeStr;

		bool			_inviteOnly;
		bool			_topicRestricted;

		std::string		_key;
		size_t			_userLimit; // If zero or less, no -l flag
		std::set<int> 	_members; // Holds the fds to the Client objects
		std::set<int>	_operators; // operators are also in the members set
		std::set<int>	_invited; // Invites are still valid even if nicknames change

		const std::string getNicknameWithRole(int clientFd) const;
};

#endif
