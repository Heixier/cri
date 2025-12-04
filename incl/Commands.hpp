#ifndef COMMANDS_HPP
#define COMMANDS_HPP

class Server;
class Client;

#include "Definitions.hpp"
#include "Numerics.hpp"

class Commands
{
	public:
		Commands(Server& server, Numerics& numerics);

		void _selectCommand(const std::string& msg, Client& client);

	private:
		Server& _server;
		Numerics&	_numerics;

		const std::vector<std::string> ircSplit(const std::string& msg);

		typedef void (Commands::*CommandPtr)(const std::vector<std::string>& args, Client& client);
		std::map<std::string, CommandPtr> _cmdList;

		void _passCommand(const std::vector<std::string>& args, Client& client);
		void _nickCommand(const std::vector<std::string>& args, Client& client);
		void _userCommand(const std::vector<std::string>& args, Client& client);
		void _joinCommand(const std::vector<std::string>& args, Client& client);
		void _privmsgCommand(const std::vector<std::string>& args, Client& client);
		void _kickCommand(const std::vector<std::string>& args, Client& client);
		void _inviteCommand(const std::vector<std::string>& args, Client& client);
		void _topicCommand(const std::vector<std::string>& args, Client& client);
		void _modeCommand(const std::vector<std::string>& args, Client& client);
		void _partCommand(const std::vector<std::string>& args, Client& client);
		void _quitCommand(const std::vector<std::string>& args, Client& client);

		bool _needMoreParamsError(int args, int min_args, const Client& client, const std::string& command) const;
		bool _alreadyRegisteredError(const Client& client) const;
};

#endif
