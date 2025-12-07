#include "../incl/Commands.hpp"
#include "../incl/Server.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"
#include "../incl/Channel.hpp"

const std::vector<std::string> Commands::ircSplit(const std::string& msg) const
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
			if (!token.empty() && token[token.length() - 1] == '\r')
				token.erase(token.length() - 1);
		}
		output.push_back(token);
	}
	return (output);
}

const std::vector<std::string> Commands::ftSplit(const std::string& msg, char delimiter) const
{
	std::istringstream iss(msg);
	std::vector<std::string> output;
	std::string token;

	while (std::getline(iss, token, delimiter))
		output.push_back(token);
	return (output);
}

Commands::Commands(Server& server, Numerics& numerics): _server(server), _numerics(numerics)
{
	_cmdList["PASS"] = &Commands::passCommand;
	_cmdList["NICK"] = &Commands::nickCommand;
	_cmdList["USER"] = &Commands::userCommand; // Username only alphabetical characters, need to add a new error message for this, not a numeric. use sendspecial func
	_cmdList["JOIN"] = &Commands::joinCommand;
	_cmdList["PRIVMSG"] = &Commands::privmsgCommand;
	_cmdList["KICK"] = &Commands::kickCommand;
	_cmdList["INVITE"] = &Commands::inviteCommand;
	_cmdList["TOPIC"] = &Commands::topicCommand;
	_cmdList["NAMES"] = &Commands::namesCommand;
	_cmdList["MODE"] = &Commands::modeCommand;
	_cmdList["PART"] = &Commands::partCommand; // leave
	_cmdList["QUIT"] = &Commands::quitCommand;

}

void Commands::selectCommand(const std::string& msg, Client& client) // execute
{
	std::ostringstream	response;
	std::string			command;

	if (!client.isAlive())
		return;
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
		if (!client.isRegistered() || command == "AUTHENTICATE" || command == "CAP" || command == "PING") // Not handling SASL and CAP (one more I forgot)
			return;
		response << client.getNickname() << ' ' << args[0]; // original command without caps
		_numerics.respond(client.getSockfd(), 421, response.str());
		return;
	}
}


void Commands::tryRegister(Client& client)
{
	if (!client.isRegistered() && client.hasPassword() && client.hasUsername() && client.hasNickname())
	{
		if (!_server.verifyPassword(client))
		{
			std::cout << "wrong password\n";
			_numerics.respond(client.getSockfd(), 464, client.getNickname());
			_numerics.fatalPasswordError(client.getSockfd());
			return;
		}
		client.setRegistered();
		_numerics.sendWelcome(client.getSockfd());
	}
}

void Commands::passCommand(const std::vector<std::string>& args, Client& client)
{
	if (alreadyRegisteredError(client))
		return;
	if (needMoreParamsError(args.size(), 2, client, args[0]))
		return;
	client.resetRegistration(); // Ensure PASS is always the first
	client.setPassword(args[1]);
}

void Commands::nickCommand(const std::vector<std::string>& args, Client& client)
{
	if (!client.hasPassword())
		return;
	if (needMoreParamsError(args.size(), 2, client, args[0]))
		return;


	// DO nickname validation here



	// Attempt registration
	client.setNickname(args[1]);
	tryRegister(client);
}

// Need to ignore ~ before username and : before realname which can have spaces
// Also, restrict username to alphanumeric characters
// Expected format: <username> 0 * <realname>
void Commands::userCommand(const std::vector<std::string>& args, Client& client)
{
	if (!client.hasPassword())
		return;
	if (alreadyRegisteredError(client))
		return;
	if (needMoreParamsError(args.size() - (args.size() >= 5 && args[4].empty() ? 1 : 0), 5, client, "USER")) // In case real name field is actually name
		return;

	// username policy only alphanumeric or ~
	for (size_t i = 0; i < args[1].size(); ++i)
	{
		if (!std::isalnum(args[1][i]) && args[1][i] != '~')
		{
			_numerics.sendNotice(client.getSockfd(), "Your username is invalid. Please make sure that your username only contains alphanumeric characters.");
			_numerics.fatalUsernameError(client.getSockfd(), "Invalid username");
			return;
		}
	}

	// Attempt registration
	client.setUsername(args[1], args[4]);
	tryRegister(client);
}

// This is not going to be the real join command, it will only accept one client and one key, but the PDF does not say it has to be the real one
// Format: <channel>, <key>
void Commands::joinCommand(const std::vector<std::string>& args, Client& client)
{
	if (needMoreParamsError(args.size(), 2, client, args[0]))
		return;

	const std::vector<std::string> joinList = ftSplit(args[1], ',');
	const std::vector<std::string> keyList = ftSplit(args.size() > 2 ? args[2] : "", ',');

	std::vector<std::string>::const_iterator it;
	for (it = joinList.begin(); it != joinList.end(); ++it)
		std::cout << *it << '\n';

	for (size_t i = 0; i < joinList.size() && i < TARGMAX; ++i)
	{
		std::cout << "i: " << i << '\n';
		std::string channelName = joinList[i];
		std::string key = i < keyList.size() ? keyList[i] : "";
	
		if (joinList[i][0] != '#') // Ensure channel prefix
		{
			noSuchChannelError(client, joinList[i]);
			continue;
		}
	
		Channel& channel = _server.getOrCreateChannel(channelName, client.getSockfd());
		if (channel.isMember(client.getSockfd())) // If user is already in channel, silently ignore
			continue;
		channel.memberJoin(client.getSockfd(), key);
	}
}

void Commands::topicCommand(const std::vector<std::string>& args, Client& client)
{
	std::ostringstream response;
	if (needMoreParamsError(args.size(), 2, client, args[0]))
		return;
	if (noSuchChannelError(client, args[1]))
		return;

	Channel& channel = _server.getChannel(args[1]);
	if (args.size() == 2)
		channel.showTopic(client.getSockfd());
	else
		channel.changeTopic(client.getSockfd(), channel.getName(), args[2]);
}

void Commands::namesCommand(const std::vector<std::string>& args, Client& client)
{
	std::ostringstream response;
	if (args.size() < 2)
	{
		// list everybody on the server //TODO
		return;
	}
	if (!_server.isChannel(args[1]))
	{
		response << client.getNickname() << ' ' << args[1];
		_numerics.respond(client.getSockfd(), 366, response.str());
		return;
	}
	Channel& channel = _server.getChannel(args[1]);
	channel.showNames(client.getSockfd());
}

void Commands::privmsgCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::kickCommand(const std::vector<std::string>& args, Client& client)
{
	(void)args, (void)client;
}
void Commands::inviteCommand(const std::vector<std::string>& args, Client& client) { (void)args, (void)client; }
void Commands::modeCommand(const std::vector<std::string>& args, Client& client)
{
	(void)args, (void)client;
	// If -l is provided a non-positive integer (0 or less), silently ignore the command
	// If +k is provided with an empty string, silently ignore the command

	// l flag goes before k

	// EXAMPLE, if key is "key"
	// :zirconium.libera.chat 324 fourthbestman #doormat +Cnstlk 5 key << Look at this ordering

}

// Same as JOIN, can fully implement if you want to support multi-channel parting, but should not need
// In addition, it doesn't seem like libera or EFnet handles the <reason> field, so just ignore as well
void Commands::partCommand(const std::vector<std::string>& args, Client& client)
{
	if (needMoreParamsError(args.size(), 2, client, args[0]))
		return;
	if (noSuchChannelError(client, args[1]))
		return;

	std::string	partMsg;
	partMsg = args[1];
	// note to MJ: handle 442 not on channel error, refer to Channel::changeTopic()

	// partClient does not broadcast correctly yet, neither does QUIT

	Channel& channel = _server.getChannel(args[1]);
	channel.partClient(client.getSockfd(), partMsg);
}


// QUIT :Remote host closed the connection << Handle reasons like these? netcat ctrl C
void Commands::quitCommand(const std::vector<std::string>& args, Client& client)
{
	std::string	dyingBreath;

	dyingBreath = ":" + client.getNickMask() + " " + args[0] + " :";
	if (args.size() > 1)
		dyingBreath += args[1];
	std::cout << "Quit message: " << dyingBreath << std::endl;
	_server.removeClientFromChannels(client, dyingBreath); // some`thing like this
	client.die();
}

bool Commands::needMoreParamsError(int args, int min_args, const Client& client, const std::string& command) const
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

bool Commands::alreadyRegisteredError(const Client& client) const
{
	if (client.isRegistered())
		return (_numerics.respond(client.getSockfd(), 462, client.getNickname()), true);
	return (false);
}

bool Commands::noSuchChannelError(const Client& client, const std::string& target) const
{
	std::ostringstream response;
	if (!_server.isChannel(target))
	{
		response << client.getNickname() << ' ' << target;
		_numerics.respond(client.getSockfd(), 403, response.str());
		return (true);
	}
	return (false);
}
