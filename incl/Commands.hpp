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

		void selectCommand(const std::string& msg, Client& client);
		void tryRegister(Client& client);

	private:
		Server& _server;
		Numerics&	_numerics;

		const std::vector<std::string> ircSplit(const std::string& msg) const;
		const std::vector<std::string> ftSplit(const std::string& msg, char delimiter) const;

		typedef void (Commands::*CommandPtr)(const std::vector<std::string>& args, Client& client);
		std::map<std::string, CommandPtr> _cmdList;

		void passCommand(const std::vector<std::string>& args, Client& client);
		void nickCommand(const std::vector<std::string>& args, Client& client);
		void userCommand(const std::vector<std::string>& args, Client& client);
		void joinCommand(const std::vector<std::string>& args, Client& client);
		void privmsgCommand(const std::vector<std::string>& args, Client& client);
		void kickCommand(const std::vector<std::string>& args, Client& client);
		void inviteCommand(const std::vector<std::string>& args, Client& client);
		void topicCommand(const std::vector<std::string>& args, Client& client);
		void namesCommand(const std::vector<std::string>& args, Client& client);
		void modeCommand(const std::vector<std::string>& args, Client& client);
		void partCommand(const std::vector<std::string>& args, Client& client);
		void quitCommand(const std::vector<std::string>& args, Client& client);
		void pingCommand(const std::vector<std::string>& args, Client& client);

		bool needMoreParamsError(int args, int min_args, const Client& client, const std::string& command) const;
		bool alreadyRegisteredError(const Client& client) const;
		bool noSuchChannelError(const Client& client, const std::string &target) const;
};

#endif
