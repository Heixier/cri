#include "../incl/Commands.hpp"
#include "../incl/Server.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"

const std::vector<std::string> Commands::ircSplit(const std::string& msg)
{
	std::istringstream			iss(msg);
	std::vector<std::string>	output;
	std::string					token;

	while (iss >> token)
	{
		if (token[0] == ':') // Handle everything after the colon as one arg
		{
			std::string remainder;
			std::getline(iss, remainder);
			token += remainder;
			token = token.substr(1);
		}
		output.push_back(token);
	}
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
	_cmdList["TEST"] = &Commands::_quitCommand;

}

void Commands::_selectCommand(const std::string& msg, Client& client) // execute
{
	std::ostringstream	response;
	std::string			command;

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
	std::vector<std::string> args = ircSplit(msg); // Split the message into tokens
	std::transform(args[0].begin(), args[0].end(), args[0].begin(), ::toupper);	//UPPERCASE the command
	command = args[0];
	std::map<std::string, CommandPtr>::iterator it = _cmdList.find(command);
	if (it != _cmdList.end())
	{
		// Unregistered client
		if (!client.isRegistered() && !(command == "PASS" || command == "USER" || command == "NICK" || command == "QUIT"))
		{
			_numerics.respond(client.getSockfd(), 451, "*"); // ERR_NOTREGISTERED
			return;
		}
		(this ->*(it -> second))(args, client);
	}
	else // Invalid command
	{
		if (!client.isRegistered() && (command == "AUTHENTICATE" || command == "CAP")) // Not handling SASL and CAP
			return;
		response << client.getNickname() << ' ' << command;
		_numerics.respond(client.getSockfd(), 421, response.str());
		return;
	}
}

// This is not going to be the real join command, it will only accept one client and one key, but the PDF does not say it has to be the real one
// Format: <channel>, <key>
void Commands::_joinCommand(const std::vector<std::string>& args, Client& client)
{
	if (_needMoreParamsError(args.size(), 2, client, "JOIN"))
		return;
	const std::string channelName = args[1];
	const std::string key = args.size() > 2 ? args[2] : "";

	// Channel class handles the rest
	_server.getChannel(channelName, client.getSockfd()).addMember(client.getSockfd(), key);
}

// BUG: PASS USER PASS NICK will take the second PASS and be valid this is incorrect, needs to be PASS THEN NICK/USER
// TODO FIX BUG
void Commands::_passCommand(const std::vector<std::string>& args, Client& client)
{
	if (_alreadyRegisteredError(client))
		return;
	if (_needMoreParamsError(args.size(), 2, client, "PASS"))
		return;
	client.setPassword(args[1]);
}

void Commands::_nickCommand(const std::vector<std::string>& args, Client& client)
{
	if (!client.hasPassword())
		return;
	if (_needMoreParamsError(args.size(), 2, client, "NICK"))
		return;




	// DO nickname validation here





	// Attempt registration
	client.setNickname(args[1]);
	if (!client.isRegistered() && client.hasPassword() && !client.getUsername().empty())
	{
		if (!client.verifyPassword())
		{
			_numerics.respond(client.getSockfd(), 464, client.getNickname());
			_numerics.passError(client.getSockfd());
			return;
		}
		_numerics.sendWelcome(client.getSockfd());
	}
}

// Need to ignore ~ before username and : before realname which can have spaces
// Also, restrict username to alphanumeric characters
// Expected format: <username> 0 * <realname>
void Commands::_userCommand(const std::vector<std::string>& args, Client& client)
{
	if (!client.hasPassword())
		return;
	if (_alreadyRegisteredError(client))
		return;
	if (_needMoreParamsError(args.size() - (args[4].empty() ? 1 : 0), 5, client, "USER")) // In case real name field is actually name
		return;

	// username policy only alphanumeric or ~
	for (size_t i = 0; i < args[1].size(); ++i)
	{
		if (!std::isalnum(args[1][i]) && args[1][i] != '~')
		{
			_numerics.sendNotice(client.getSockfd(), "Your username is invalid. Please make sure that your username only contains alphanumeric characters.");
			_numerics.usernameError(client.getSockfd(), "Invalid username");
			return;
		}
	}

	// Attempt registration
	client.setUsername(args[1], args[4]);
	if (!client.isRegistered() && client.hasPassword() && !client.getNickname().empty())
	{
		if (!client.verifyPassword())
		{
			_numerics.respond(client.getSockfd(), 464, client.getNickname());
			client.die(); // terminate connection if password is incorrect
			return;
		}
		_numerics.sendWelcome(client.getSockfd());
	}
}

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

bool Commands::_needMoreParamsError(int args, int min_args, const Client& client, const std::string& command) const
{
	std::ostringstream response;
	if (args < min_args)
	{
		response << client.getNickname() << ' ' << command;
		_numerics.respond(client.getSockfd(), 461, response.str());
		return (true);
	}
	return (false);
}

bool Commands::_alreadyRegisteredError(const Client& client) const
{
	if (client.isRegistered())
		return (_numerics.respond(client.getSockfd(), 462, client.getNickname()), true);
	return (false);
}
