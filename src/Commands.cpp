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

Commands::Commands(Server& server): _server(server), _numerics(Numerics(_server))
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
	std::vector<std::string> response;
	if (msg.empty()) // ignore empty messages // don't forget the /r when splitting
		return;
	if (msg.length() > MSG_MAX_LEN)
	{
		response.push_back(client.getNickname()); // If client has no nickname, nickname should be represented by *
		response.push_back(_numerics.getNumeric(417));

		_numerics.send(client.getSockfd(), 417, response);
		return;
	}

	const std::vector<std::string> args = ftSplit(msg);
	// Split into tokens then check the first value

	// Transform the command to uppercase

	std::string command;
	std::transform(args[0].begin(), args[0].end(), command.begin(), ::toupper);

	std::map<std::string, CommandPtr>::iterator it = _cmdList.find(command);

	if (it != _cmdList.end())
		(this ->*(it -> second))(msg, client); // wtf is this syntax
	else
	{
		response.push_back(client.getNickname());
		response.push_back(command);
		_numerics.send(client.getSockfd(), 421, response);
		return;
	}
}

// void Commands::_passCommand(const std::string& msg, Client& client)
// {

// }

// void Commands::_joinCommand(const std::string& msg, Client& client)
// {
// 	if (!client.isRegistered())
// 		throw (462);

// 	std::string targetChannel = "#newchannel555";
// 	// Only when succeed
// 	// Broadcast message
// }



void Commands::_passCommand(const std::string& msg, Client& client)  { (void)msg, (void)client; } 
void Commands::_nickCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_userCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_joinCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_privmsgCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_kickCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_inviteCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_topicCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_modeCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_partCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }
void Commands::_quitCommand(const std::string& msg, Client& client) { (void)msg, (void)client; }