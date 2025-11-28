#ifndef COMMANDS_HPP
#define COMMANDS_HPP

class Server;
class Client;

#include "Numerics.hpp"
#include "Definitions.hpp"

class Commands
{
	public:
		Commands(Server& server);

		void _selectCommand(const std::string& msg, Client& client);

	private:
		Server& _server;
		Numerics	_numerics;

		const std::vector<std::string> ftSplit(const std::string& msg);

		typedef void (Commands::*CommandPtr)(const std::string&, Client&);
		std::map<std::string, CommandPtr> _cmdList;

		void _passCommand(const std::string& msg, Client& client);
		void _nickCommand(const std::string& msg, Client& client);
		void _userCommand(const std::string& msg, Client& client);
		void _joinCommand(const std::string& msg, Client& client);
		void _privmsgCommand(const std::string& msg, Client& client);
		void _kickCommand(const std::string& msg, Client& client);
		void _inviteCommand(const std::string& msg, Client& client);
		void _topicCommand(const std::string& msg, Client& client);
		void _modeCommand(const std::string& msg, Client& client);
		void _partCommand(const std::string& msg, Client& client);
		void _quitCommand(const std::string& msg, Client& client);

};

#endif