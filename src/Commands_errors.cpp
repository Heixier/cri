#include "../incl/Commands.hpp"
#include "../incl/Server.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"
#include "../incl/Channel.hpp"

bool Commands::noSuchNickError(const Client& client, const std::string& target) const
{
	std::ostringstream response;
	if (!_server.isClient(target))
	{
		response << client.getNickname() << ' ' << target;
		_numerics.respond(client.getSockfd(), 401, response.str());
		return (true);
	}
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

void Commands::cannotSentToChannelError(const Client& client, const Channel& channel) const
{
	std::ostringstream response;

	response << client.getNickname() << ' ' << channel.getName();
	_numerics.respond(client.getSockfd(), 404, response.str());
}

bool Commands::noRecipientError(const Client& client, const std::vector<std::string>& args) const
{
	if (args.size() < 2 || args[1].empty())
	{
		_numerics.respond(client.getSockfd(), 411, client.getNickname());
		return (true);
	}
	return (false);
}

bool Commands::noTextToSendError(const Client& client, const std::vector<std::string>& args) const
{
	if (args.size() < 3 || args[2].empty())
	{
		_numerics.respond(client.getSockfd(), 412, client.getNickname());
		return (true);
	}
	return (false);
}

bool Commands::erroneousNicknameError(const Client& client, const std::string& nickname) const
{
	std::ostringstream response;
	const std::string whitelist = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz([]{})\\|"; // when you give a lazy person a task

	if (nickname.find_first_not_of(whitelist) != std::string::npos)
	{
		response << client.getNickname() << ' ' << nickname;
		_numerics.respond(client.getSockfd(), 432, response.str());
		return (true);
	}
	return (false);
}

bool Commands::userNotInChannelError(const Client& client, const std::string& target, const Channel& channel) const
{
	std::ostringstream response;
	if (!channel.isMember(target))
	{
		response << client.getNickname() << ' ' << target << ' ' << channel.getName();
		_numerics.respond(client.getSockfd(), 441, response.str());
		return (true);
	}
	return (false);
}

bool Commands::notOnChannelError(const Client& client, const Channel& channel) const
{
	std::ostringstream response;
	if (!channel.isMember(client.getSockfd()))
	{
		response << client.getNickname() << ' ' << channel.getName();
		_numerics.respond(client.getSockfd(), 442, response.str());
		return (true);
	}
	return (false);
}

bool Commands::userOnChannelError(const Client& client, const Channel& channel, const std::string& invitee) const
{
	std::ostringstream response;
	if (_server.isClient(invitee) && channel.isMember(_server.getClient(invitee).getSockfd()))
	{
		response << client.getNickname() << ' ' << invitee << ' ' << channel.getName();
		_numerics.respond(client.getSockfd(), 443, response.str());
		return (true);
	}
	return (false);
}

bool Commands::needMoreParamsError(const Client& client, const std::vector<std::string>& args, int min_args, const std::string& command) const
{
	std::ostringstream response;
	int argsFound = 0;

	for (std::vector<std::string>::const_iterator it = args.begin(); it != args.end(); ++it)
	{
		if (!it -> empty())
			++argsFound;
	}
	if (argsFound < min_args)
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

bool Commands::chanOPrivsNeededError(const Client& client, const Channel& channel) const
{
	std::ostringstream response;
	if (!channel.isOperator(client.getSockfd()))
	{
		response << client.getNickname() << ' ' << channel.getName();
		_numerics.respond(client.getSockfd(), 482, response.str());
		return (true);
	}
	return (false);
}
