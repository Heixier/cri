#include "../incl/Commands.hpp"
#include "../incl/Server.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"

Commands::Commands(Server& server): _server(server)
{
	_cmdList["PASS"] = &Commands::_passCommand;
	_cmdList["NICK"] = &Commands::_nickCommand;
	_cmdList["USER"] = &Commands::_userCommand;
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
	// Split into tokens then check the first value

	// Transform the command to uppercase

	std::string command = "PASS"; // temp

	std::map<std::string, CommandPtr>::iterator it = _cmdList.find(command);

	if (it != _cmdList.end())
		(this ->*(it -> second))(msg, client); // wtf is this syntax
	else
		// Error not found from Numerics class 421 
		return; // temp
}

// void Commands::_selectCommand(const std::string& msg, Client& client)
// {
// 	std::string command = "PASS";
// 	if (command == "PASS")
// 		_passCommand(msg, client);
// 	else if (command == "NICK")
// 		_nickCommand(msg, client);
// }

void Commands::_passCommand(const std::string& msg, Client& client)
{

}

void Commands::_joinCommand(const std::string& msg, Client& client)
{
	if (!client.isRegistered())
		throw (462);

	std::string targetChannel = "#newchannel555";
	// Only when succeed
	// Broadcast message
}
