#ifndef COMMANDS_HPP
#define COMMANDS_HPP

class Server;
class Client;
class Channel;

#include "Definitions.hpp"
#include "Numerics.hpp"

class Commands
{
	public:
		typedef	std::vector<std::string>							vecStr;
		typedef	std::vector<std::string>::iterator					itVecStr;
		typedef	std::vector<std::string>::const_iterator			citVecStr;


		Commands(Server& server, Numerics& numerics);

		void selectCommand(const std::string& msg, Client& client);

	private:
		Server& _server;
		Numerics&	_numerics;

		typedef void (Commands::*CommandPtr)(const std::vector<std::string>& args, Client& client);
		typedef std::string (Commands::*modeFuncPtr)(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr);
		std::vector<char, modeFuncPtr> 		_modeList;
		std::map<std::string, CommandPtr>	_cmdList;
		std::set<std::string>				_ignoredCmds;
		std::set<std::string>				_preRegisterCmds; // commands that can be used before registration

		std::string							_modeFlags;

		const std::vector<std::string> ircSplit(const std::string& msg) const;
		const std::vector<std::string> ftSplit(const std::string& msg, char delimiter) const;

		void tryRegister(Client& client);
		bool isIgnoredCommand(const std::string& command) const;
		bool isPreRegisterCommand(const std::string& command) const;

		void capCommand(const std::vector<std::string>& args, Client& client);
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

		// void modeKey(int action, const std::vector<std::string>& args, Channel& channel);
		// void modeLimit(int action, const std::vector<std::string>& args, Channel& channel);
		// void modeOperator(int action, const std::vector<std::string>& args, Channel& channel);
		
		// void modeInvite(int action, const std::vector<std::string>& args, Channel& channel);
		// void modeTopicRestrict(int action, const std::vector<std::string>& args, Channel& channel);

		bool noSuchChannelError(const Client& client, const std::string &target) const;
		bool erroneousNicknameError(const Client& client, const std::string& nickname) const;
		bool userNotInChannelError(const Client& client, const std::string& target, const Channel& channel) const;
		bool notOnChannelError(const Client& client, const Channel& channel) const;
		bool needMoreParamsError(const Client& client, int args, int min_args, const std::string& command) const;
		bool alreadyRegisteredError(const Client& client) const;
		bool chanOPrivsNeededError(const Client& client, const Channel& channel) const;

		bool modeFlagRecognised(char flag) const;

		bool modeConsumeArgs(const Client& client, const std::vector<std::string>& args, std::vector<t_mode>& flags) const;

		std::string modeFlagInviteOnly(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr);
		std::string modeFlagTopicRestrict(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr);
		std::string modeFlagKey(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr);
		std::string modeFlagOperator(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr);
		std::string modeFlagLimit(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr);
};

#endif
