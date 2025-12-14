#include "../incl/Commands.hpp"
#include "../incl/Server.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"
#include "../incl/Channel.hpp"

Commands::Commands(Server& server, Numerics& numerics): _server(server), _numerics(numerics)
{
	_modeFlags = MODES;

	_ignoredCmds.insert("AUTHENTICATE");

	_preRegisterCmds.insert("CAP");
	_preRegisterCmds.insert("PASS");
	_preRegisterCmds.insert("USER");
	_preRegisterCmds.insert("NICK");
	_preRegisterCmds.insert("QUIT");

	_cmdList["CAP"] = &Commands::capCommand;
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
	_cmdList["PART"] = &Commands::partCommand;
	_cmdList["QUIT"] = &Commands::quitCommand;
	_cmdList["PING"] = &Commands::pingCommand;
	_cmdList["WHOIS"] = &Commands::whoIsCommand;
}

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

void Commands::tryRegister(Client& client)
{
	if (client.isCapReady() &&
	!client.isRegistered() &&
	client.hasPassword() &&
	client.hasUsername() &&
	client.hasNickname())
	{
		if (!_server.verifyPassword(client))
		{
			_numerics.respond(client.getSockfd(), 464, client.getNickname());
			_numerics.fatalPasswordError(client.getSockfd());
			return;
		}

		// username policy only alphanumeric or ~
		std::string username = client.getUsername();
		for (size_t i = 0; i < username.size(); ++i)
		{
			if (!std::isalnum(username[i]) && username[i] != '~')
			{
				_numerics.sendNotice(client.getSockfd(), "Your username is invalid. Please make sure that your username only contains alphanumeric characters.");
				_numerics.fatalUsernameError(client.getSockfd(), username);
				return;
			}
		}

		client.setRegistered();
		_numerics.sendWelcome(client.getSockfd());
	}
}

bool Commands::isIgnoredCommand(const std::string& command) const { return (_ignoredCmds.find(command) != _ignoredCmds.end()); }
bool Commands::isPreRegisterCommand(const std::string& command) const { return (_preRegisterCmds.find(command) != _preRegisterCmds.end()); }

void Commands::selectCommand(const std::string& msg, Client& client) // execute
{
	std::ostringstream	response;
	std::string			rawCommand;

	if (!client.isAlive())
		return;
	if (msg.empty()) // ignore empty messages // don't forget the /r/n format swhen splitting
		return;
	if (msg.length() > MSG_MAX_LEN) // ERR_INPUTTOOLONG
	{
		if (!client.isRegistered()) // No response until registered
			return;
		response << client.getNickname();
		_numerics.respond(client.getSockfd(), 417, response.str());
		return;
	}
	std::vector<std::string> args = ircSplit(msg); // Split the message into tokens

	rawCommand = args[0];
	std::transform(args[0].begin(), args[0].end(), args[0].begin(), ::toupper);	// Normalise command to uppercase

	if (isIgnoredCommand(args[0]))
		return;

	std::map<std::string, CommandPtr>::iterator it = _cmdList.find(args[0]);
	if (it != _cmdList.end())
	{
		// ERR_NOTREGISTERED
		if (!client.isRegistered() && !(isPreRegisterCommand(args[0])))
		{
			_numerics.respond(client.getSockfd(), 451, "*");
			return;
		}
		(this ->*(it -> second))(args, client);
	}
	else // ERR_UNKNOWNCOMMAND
	{
		if (!client.isRegistered())
			return;
		response << client.getNickname() << ' ' << rawCommand; // original command without caps
		_numerics.respond(client.getSockfd(), 421, response.str());
		return;
	}
}

// https://ircv3.net/specs/extensions/capability-negotiation.html
void Commands::capCommand(const std::vector<std::string>& args, Client& client)
{
	std::ostringstream response;

	if (needMoreParamsError(client, args, 2, args[0]))
		return;

	std::string subcommand = args[1];
	std::transform(subcommand.begin(), subcommand.end(), subcommand.begin(), ::toupper);

	if (subcommand == "LS")
	{
		if (!client.isRegistered())
			client.setCapReadyState(false);
		response << "CAP " << client.getNickname() << " LS :" << CAPABILITIES;
		_numerics.respond(client.getSockfd(), response.str());
		return;
	}

	if (subcommand == "LIST")
	{
		response << "CAP " << client.getNickname() << " LIST :";
		_numerics.respond(client.getSockfd(), response.str());
		return;
	}

	if (subcommand == "REQ")
	{
		if (args.size() < 3 || (args.size() == 3 && args[2].empty()))
			return;
		response << "CAP " << client.getNickname() << " NAK :" << args[2];
		_numerics.respond(client.getSockfd(), response.str());
		return;
	}

	if (subcommand == "END")
	{
		if (!client.isRegistered())
			client.setCapReadyState(true);
		tryRegister(client);
		return;
	}

	response << client.getNickname() << ' ' << args[0];
	_numerics.respond(client.getSockfd(), 410, response.str());
}

void Commands::passCommand(const std::vector<std::string>& args, Client& client)
{
	if (alreadyRegisteredError(client))
		return;
	if (needMoreParamsError(client, args, 2, args[0]))
		return;
	client.resetRegistration(); // Ensure PASS is always the first
	client.setPassword(args[1]);
}

void Commands::nickCommand(const std::vector<std::string>& args, Client& client)
{
	std::ostringstream response;
	if (!client.hasPassword())
		return;
	if (args.size() < 2 || (args.size() == 2 && args[1].empty())) // ERR_NONICKNAMEGIVEN
	{
		_numerics.respond(client.getSockfd(), 431, client.getNickname());
		return;
	}

	const std::string& nickname = args[1].substr(0, NICKLEN); // Truncate nickname
	if (erroneousNicknameError(client, nickname))
		return;

	if (_server.caseInsensitiveCompare(client.getNickname(), nickname)) // Nickname same as previous = ignore
		return;

	if (_server.isClient(nickname)) // ERR_NICKNAMEINUSE
	{
		response << client.getNickname() << ' ' << nickname;
		_numerics.respond(client.getSockfd(), 433, response.str());
		return;
	}

	if (!client.isRegistered())
	{
		client.setNickname(nickname);
		tryRegister(client);
		return;
	}

	response << ':' << client.getNickMask() << " NICK :" << nickname;
	client.setNickname(nickname);
	client.setNickMask();
	client.addToSendBuffer(response.str());
	_server.broadcastToPeers(client, response.str());
}

// Also, restrict username to alphanumeric characters
// Expected format: <username> 0 * <realname>
void Commands::userCommand(const std::vector<std::string>& args, Client& client)
{
	if (!client.hasPassword())
		return;
	if (alreadyRegisteredError(client))
		return;
	// if (needMoreParamsError(client, args.size() - (args.size() >= 5 && args[4].empty() ? 1 : 0), 5, "USER")) // In case real name field is actually name
	// 	return;
	if (needMoreParamsError(client, args, 5, "USER")) // In case real name field is actually name
		return;

	// Attempt registration
	client.setUsername(args[1], args[4]);
	tryRegister(client);
}

// Format: <channel,> <key,> // can have multiple targets
void Commands::joinCommand(const std::vector<std::string>& args, Client& client)
{
	if (needMoreParamsError(client, args, 2, args[0]))
		return;

	const std::vector<std::string> joinList = ftSplit(args[1], ',');
	const std::vector<std::string> keyList = ftSplit(args.size() > 2 ? args[2] : "", ',');

	for (size_t i = 0; i < joinList.size() && i < TARGMAX; ++i)
	{
		std::string channelName = joinList[i];

		std::string key = i < keyList.size() ? keyList[i] : "";
		if (channelName.empty())
			continue;
		if (channelName[0] != '#' ||
			channelName.find(0x20) != std::string::npos ||
			channelName.find(0x07) != std::string::npos ||
			channelName.find(0x2C) != std::string::npos)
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
	if (needMoreParamsError(client, args, 2, args[0]))
		return;
	if (noSuchChannelError(client, args[1]))
		return;

	Channel& channel = _server.getChannel(args[1]);
	if (args.size() == 2)
		channel.showTopic(client.getSockfd());
	else
		channel.changeTopic(client.getSockfd(), channel.getName(), args[2].substr(0, TOPICLEN));
}

void Commands::namesCommand(const std::vector<std::string>& args, Client& client)
{
	std::ostringstream response;
	if (needMoreParamsError(client, args, 2, args[0])) // Not gonna handle global names list
		return;
	if (!_server.isChannel(args[1]))
	{
		response << client.getNickname() << ' ' << args[1];
		_numerics.respond(client.getSockfd(), 366, response.str());
		return;
	}
	Channel& channel = _server.getChannel(args[1]);
	channel.showNames(client.getSockfd());
}

void Commands::privmsgCommand(const std::vector<std::string>& args, Client& client)
{
	std::string	msg;

	if (noRecipientError(client, args))
		return;
	if (noTextToSendError(client, args))
		return;

	const vecStr	targList = ftSplit(args[1], ',');

	for (size_t i = 0; i < targList.size() && i < TARGMAX; ++i)
	{
		std::string target = targList[i];
		msg = ":" + client.getNickMask() + " " + args[0] + " " + target + " :" + args[2];

		if (_server.isChannel(target))
		{
			_server.getChannel(target).broadcast(msg, client.getSockfd());
			ahoyBot(_server.getChannel(target), msg);
		}
		else if (!noSuchNickError(client, target))
			_server.getClient(target).addToSendBuffer(msg); 
	}

	// for (citVecStr i = targList.begin(); i != targList.end(); ++i)	//want to limit to MAXTARGs?
	// {
	// 	msg = ":" + client.getNickMask() + " " + args[0] + " " + *i 
	// 	+ " :" + args[2];
	// 	if ((*i)[0] == CHANNELINDICATOR)	//channel
	// 	{
	// 		if (noSuchNickError(client, *i))
	// 			continue;
	// 		Channel&	targChan = _server.getChannel(*i);
	// 		// if (notOnChannelError(client, targChan))
	// 		// {
	// 		// 	this->cannotSentToChannelError(client, targChan);
	// 		// 	continue;
	// 		// }
	// 		targChan.broadcast(msg, client.getSockfd());
	// 	}
	// 	else								//user
	// 	{
	// 		if (noSuchNickError(client, *i))
	// 			continue;
	// 		Client&	targClient = _server.getClient(*i);
	// 		targClient.addToSendBuffer(msg);
	// 	}
	// }
}

// And yes, you can indeed kick yourself
void Commands::kickCommand(const std::vector<std::string>& args, Client& client)
{
	if (needMoreParamsError(client, args, 3, args[0]))
		return;
	if (noSuchChannelError(client, args[1]))
		return;

	const std::vector<std::string> kickList = ftSplit(args[2], ',');
	const std::string reason = (args.size() > 3 && !args[3].empty()) ? args[3] : "no reason lol"; // Fallback to default reason if reason is not provided
	std::ostringstream response;

	Channel& channel = _server.getChannel(args[1]);
	for (size_t i = 0; i < kickList.size() && i < TARGMAX; ++i)
	{
		if (notOnChannelError(client, channel))
			continue;
		if (chanOPrivsNeededError(client, channel))
			continue;
		if (userNotInChannelError(client, kickList[i], channel))
			continue;
		Client& target = _server.getClient(kickList[i]);
		response << ':' << client.getNickMask() << " KICK " << channel.getName() << ' ' << kickList[i] << " :" << reason;
		channel.broadcast(response.str());
		channel.eraseClient(target.getSockfd());
	}
}

// INVITE <nickname> <channel>
void Commands::inviteCommand(const std::vector<std::string>& args, Client& client)
{
	if (needMoreParamsError(client, args, 3, args[0]))
		return;
	if (noSuchChannelError(client, args[2]))
		return;
	Channel& channel = _server.getChannel(args[2]);
	if (notOnChannelError(client, channel))
		return;
	if (chanOPrivsNeededError(client, channel))
		return;
	if (noSuchNickError(client, args[1]))
		return;
	if (userOnChannelError(client, channel, args[1]))
		return;
	channel.inviteClient(client, args[1]);
}

void Commands::modeCommand(const std::vector<std::string>& args, Client& client)
{
	std::ostringstream response;

	if (needMoreParamsError(client, args, 2, args[0]))
		return;
	if (_server.isClient(args[1])) // Ignore user mode changes
		return;
	if (noSuchChannelError(client, args[1]))
		return;

	Channel& channel = _server.getChannel(args[1]);
	if (args.size() == 2 || (args.size() == 3 && args[2].empty())) // 324 RPL_CHANNELMODEIS and 329 RPL_CREATIONTIME
	{
		response << "324 " << client.getNickname() << ' ' << channel.getName() << ' ' << channel.getModeStr(); // TODO write a generate full mode string function to add the parameters for each mode e.g. userlimit and key
		_numerics.respond(client.getSockfd(), response.str());
		response.str("");

		response << "329 " << client.getNickname() << ' ' << channel.getName() << ' ' << channel.getCreationTime();
		_numerics.respond(client.getSockfd(), response.str());
		return;
	}

	if (args[2].size() > MODESLIMIT / 2)
	{
		response << ':' << client.getNickMask() << " MODE " << channel.getName() << ' ' << "ERROR: Too many flags for me (RPL_ISUPPORT)";
		client.addToSendBuffer(response.str());
		return;
	}

	if (args.size() == 3 && args[2] == "b")
	{
		response << client.getNickname() << ' ' << channel.getName();
		_numerics.respond(client.getSockfd(), 368, response.str());
		return;
	}

	if (notOnChannelError(client, channel))
		return;
	if (chanOPrivsNeededError(client, channel))
		return;

	std::vector<t_mode> flags;
	if (!modeConsumeArgs(client, args, flags))
		return;

	std::vector<t_mode> appliedFlags; // Flags that were actually successfully applied

	for (size_t i = 0; i < flags.size(); ++i) // oh look who is paranoid about iterator invalidations
	{
		if (applyMode(client, channel, flags[i]))
			appliedFlags.push_back(flags[i]);
	}

	if (appliedFlags.empty())
		return; // No changes made

	const std::string modeString = modeGenerateStringWithArgs(appliedFlags);

	// Do the broadcast in channel
	response << ':' << client.getNickMask() << " MODE " << channel.getName() << ' ' << modeString;
	channel.broadcast(response.str());
}

// Same as JOIN, can fully implement if you want to support multi-channel parting, but should not need
void Commands::partCommand(const std::vector<std::string>& args, Client& client)
{
	if (needMoreParamsError(client, args, 2, args[0]))
		return;
	const vecStr	partList = ftSplit(args[1], ',');
	for (citVecStr i = partList.begin(); i != partList.end(); ++i)
	{
		if (noSuchChannelError(client, *i))
			continue;
		Channel& channel = _server.getChannel(*i);
		if (notOnChannelError(client, channel))
			continue;
		std::string	partingBreath;
		partingBreath = ":" + client.getNickMask() + " " + args[0] + " " + channel.getName() + " :";
		if (args.size() > 2)
			partingBreath += args[2];
		else
			partingBreath += DEFAULT_PARTMSG;
		channel.broadcast(partingBreath);
		channel.eraseClient(client.getSockfd());
	}
}

// QUIT :Remote host closed the connection << Handle reasons like these? netcat ctrl C
void Commands::quitCommand(const std::vector<std::string>& args, Client& client)
{
	std::string	dyingBreath;
	std::string reason;

	dyingBreath = ":" + client.getNickMask () + " " + args[0] + " :";
	if (args.size() > 1)
		reason += args[1];
	else
		reason += DEFAULT_QUITMSG;
	dyingBreath += reason;
	_server.removeClientFromChannels(client, dyingBreath);
	dyingBreath += "\r\nERROR :Closing Link: " + client.getIPAddr() + " (" + reason + ")";
	client.addToSendBuffer(dyingBreath);
	client.die();
}

void Commands::pingCommand(const std::vector<std::string>& args, Client& client)
{
	std::ostringstream response;
	if (needMoreParamsError(client, args, 2, args[0]))
		return;
	if (args.size() > 2)
	{
		if (args[2] != SERVER_NAME) // 402 NOSUCHSERVER
		{
			response << client.getNickname() << ' ' << args[2];
			_numerics.respond(client.getSockfd(), 402, response.str());
			return;
		}
	}
	response << "PONG " << SERVER_NAME << " :" << args[1];
	_numerics.respond(client.getSockfd(), response.str());
}

void Commands::whoIsCommand(const std::vector<std::string>& args, Client& client)
{
	(void)args;
	(void)client;
	return; // just always 401 nosuchnick?
}

void Commands::ahoyBot(Channel& channel, const std::string& message)
{
	std::string uppercase = message;
	std::string chanName = channel.getName();
	std::string nickMask = "AHOYBot!ahoy@ahoy";

	std::transform(uppercase.begin(), uppercase.end(), uppercase.begin(), ::toupper);

	if (uppercase.find("AHOY") == std::string::npos)
		return;

	std::ostringstream response;

	response << ':' << nickMask << " JOIN " << chanName << "\r\n";
	response << ':' << nickMask << " PRIVMSG " << chanName << " :AHOY\r\n";
	response << ':' << nickMask << " PART " << chanName << " :AHOY";
	channel.broadcast(response.str());
}