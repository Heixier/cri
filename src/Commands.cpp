#include "../incl/Commands.hpp"
#include "../incl/Server.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"

const std::vector<std::string> Commands::ftSplit(const std::string& msg)
{
	std::istringstream			iss(msg);
	std::vector<std::string>	output;
	std::string					token;

	while (iss >> token)
		output.push_back(token);
	return (output);
}

Commands::Commands(Server& server, Numerics& numerics): _server(server), _numerics(numerics)
{
	_cmdList["PASS"] = &Commands::_passCommand;
	_cmdList["NICK"] = &Commands::_nickCommand;
	_cmdList["USER"] = &Commands::_userCommand; // Username only alphabetical characters, need to add a new error message for this, not a numeric. use sendspecial func
	_cmdList["JOIN"] = &Commands::_joinCommand;
	_cmdList["PRIVMSG"] = &Commands::_privmsgCommand;
	_cmdList["KICK"] = &Commands::_kickCommand;
	_cmdList["INVITE"] = &Commands::_inviteCommand;
	_cmdList["TOPIC"] = &Commands::_topicCommand;
	_cmdList["MODE"] = &Commands::_modeCommand;
	_cmdList["PART"] = &Commands::_partCommand; // leave 
	_cmdList["QUIT"] = &Commands::_quitCommand;
}

void Commands::_selectCommand(const std::string& msg, Client& client)
{
	std::ostringstream response;
	if (msg.empty()) // ignore empty messages // don't forget the /r/n format swhen splitting
		return;
	if (msg.length() > MSG_MAX_LEN) // Optionally, truncate the message like most servers do
	{
		if (!client.isRegistered()) // No response until registered
			return;
		response << client.getNickname();
		_numerics.respond(client.getSockfd(), 417, response.str());
		return;
	}
	const std::vector<std::string> args = ftSplit(msg); // Split the message into tokens

	std::string command;
	std::transform(args[0].begin(), args[0].end(), command.begin(), ::toupper); // Get the command
	std::map<std::string, CommandPtr>::iterator it = _cmdList.find(command);

	if (it != _cmdList.end())
	{
		// Don't respond to an unregistered client // Handle password separately?
		if (!client.isRegistered() && command == "PASS" || command == "USER" || command == "NICK")
			return;
		(this ->*(it -> second))(args, client);
	}
	else // No command found
	{
		if (!client.isRegistered())
			return;
		response << client.getNickname() << ' ' << command;
		_numerics.respond(client.getSockfd(), 421, response.str());
		return;
	}
}

// void Commands::_passCommand(const std::string& msg, Client& client)
// {

// }

// This is not going to be the real join command, it will only accept one client and one key, but the PDF does not say it has to be the real one
// Format: <channel>, <key>
void Commands::_joinCommand(const std::vector<std::string>& args, Client& client)
{
	std::ostringstream response;
	if (args.size() < 2) // ERR_NEEDMOREPARAMS
	{
		response << client.getNickname() << ' ' << "JOIN";
		_numerics.respond(client.getSockfd(), 461, response.str());
	}
	const std::string channelName = args[1];
	const std::string key = args.size() > 2 ? args[2] : "";

	// Channel class handles the rest of the errors
	_server.getChannel(channelName, client.getSockfd()).addMember(client.getSockfd(), key);
}

void Commands::_passCommand(const std::vector<std::string>& args, Client& client)  { (void)args, (void)client; } 
void Commands::_nickCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::_userCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::_privmsgCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::_kickCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::_inviteCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::_topicCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::_modeCommand(const std::vector<std::string>& args, Client& client)
{
	(void)args, (void)client;
	// If -l is provided a non-positive integer (0 or less), silently ignore the command
	// If +k is provided with an empty string, silently ignore the command

	// l flag goes before k

	// EXAMPLE, if key is "key"
	// :zirconium.libera.chat 324 fourthbestman #doormat +Cnstlk 5 key << Look at this ordering

}
void Commands::_partCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::_quitCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }