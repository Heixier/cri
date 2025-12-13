#include "../incl/Commands.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"
#include "../incl/Channel.hpp"

bool Commands::modeFlagRecognised(char c) const
{
	return (_modeFlags.find(c) != std::string::npos);
}

bool Commands::modeConsumeArgs(const Client& client, const std::vector<std::string>& args, std::vector<t_mode>& flags) const
{
	std::ostringstream response;
	std::string modeString = args[2];
	std::vector<std::string> argsBuffer(args.begin() + 3, args.end());
	std::reverse(argsBuffer.begin(), argsBuffer.end()); // More efficient to erase from back vs front

	t_mode flagInfo;

	bool adding = true; // '+' by default

	for (size_t i = 0; i < modeString.size(); ++i)
	{
		if (modeString[i] == '-')
			adding = false;
		else if (modeString[i] == '+')
			adding = true;
		else if (modeString[i] == 'o' || (adding && modeString[i] == 'l')) // mandatory args; l only needs it when adding
		{
			if (argsBuffer.empty())
			{
				response << client.getNickname() << ' ' << args[0];
				_numerics.respond(client.getSockfd(), 461, response.str());
				return (false);
			}
			flagInfo.adding = adding;
			flagInfo.flag = modeString[i];
			flagInfo.arg = argsBuffer.back();
			argsBuffer.pop_back();
			flags.push_back(flagInfo);
		}
		else if (modeString[i] == 'k') // optional args
		{
			flagInfo.adding = adding;
			flagInfo.flag = modeString[i];

			if (!argsBuffer.empty())
			{
				flagInfo.arg = argsBuffer.back();
				argsBuffer.pop_back();
			}
			else
				flagInfo.arg = "";
			flags.push_back(flagInfo);
		}
		else if (modeFlagRecognised(modeString[i])) // No need arg
		{
			flagInfo.adding = adding;
			flagInfo.flag = modeString[i];
			flagInfo.arg = "";
			flags.push_back(flagInfo);
		}
		else
		{
			response << client.getNickname() << ' ' << modeString[i];
			_numerics.respond(client.getSockfd(), 472, response.str());
			return (false);
		}
	}
	return (true);
}



// These functions return an argument, we will need to remove all empty args later using erase remove idiom
std::string Commands::modeFlagInviteOnly(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr)
{
	(void)client;
	(void)channel;

	newModeStr += (info.adding ? '+' : '-') + info.flag;
	return (info.arg);
}

std::string Commands::modeFlagTopicRestrict(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr)
{
	(void)client;
	(void)channel;
	
	newModeStr += (info.adding ? '+' : '-') + info.flag;
	return (info.arg);
}

std::string Commands::modeFlagKey(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr)
{
	(void)client;
	(void)channel;
	
	newModeStr += (info.adding ? '+' : '-') + info.flag;

	if (info.adding)
		return (channel.setKey(info.arg), info.arg);
	return (channel.setKey(""), "");
}
std::string Commands::modeFlagOperator(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr)
{
	newModeStr += (info.adding ? '+' : '-') + info.flag; // ?? how do I handle this?

	if (userNotInChannelError(client, info.arg, channel))
	{
		return (info.arg);
	}
	channel.opClient(_server.getClient(info.arg).getSockfd());
		return (info.arg);
}

std::string Commands::modeFlagLimit(Client& client, Channel& channel, const t_mode& info, std::string& newModeStr)
{
	(void)client;

	std::istringstream iss;
	int limit;

	iss.str(info.arg);
	iss >> limit;
	if (iss.fail() && !iss.eof())
		return (""); // fail silently ? 
	channel.setUserLimit(limit);
	newModeStr += (info.adding ? '+' : '-') + info.flag; // before or after?

	return (info.arg);
}
