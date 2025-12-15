#include "../incl/Commands.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"
#include "../incl/Channel.hpp"

static int convertToPositiveNonZeroInteger(const std::string& string)
{
	std::istringstream iss(string);
	int buffer;

	iss >> buffer;
	if (iss.fail() || !iss.eof() || buffer <= 0)
		return (-1);
	return (buffer);
}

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

			if (!argsBuffer.empty() && adding) // Do not consume if not adding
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

bool Commands::applyMode(Client& client, Channel& channel, const t_mode& info)
{
	switch (info.flag) {
		case 'i':
			channel.setInviteOnly(info.adding);
			return (true);

		case 't':
			channel.setTopicRestricted(info.adding);
			return (true);

		case 'k':
			if (info.adding)
			{
				if (info.arg.empty())
					return (false);
				channel.setKey(info.arg); // Empty key == no key, should be the same behaviour
			}
			else
				channel.setKey("");
			return (true);

		case 'o':
			if (userNotInChannelError(client, info.arg, channel))
				return (false);
			if (info.adding)
			{
				// if (channel.isOperator(info.arg))
					// return (false);
				channel.opClient(_server.getClient(info.arg).getSockfd());
			}
			else
			{
				if (!channel.isOperator(info.arg))
					return (false);
				channel.unOpClient(_server.getClient(info.arg).getSockfd());
			}
			return (true);

		case 'l':
			if (info.adding)
			{
				int limit = convertToPositiveNonZeroInteger(info.arg);
				if (limit <= 0)
					return (false);
				channel.setUserLimit(limit);
				return (true);
			}
			else
			{
				channel.setUserLimit(0);
				return (true);
			}
		
		default:
			return (false);
	}
	return (false);
}

const std::string Commands::modeGenerateStringWithArgs(const std::vector<t_mode>& flags) const
{
	if (flags.empty())
		throw std::runtime_error("Cannot generate modestring from empty vector!");

	bool adding = flags[0].adding;
	std::string modeString = adding ? "+" : "-";
	std::vector<std::string> args;

	for (std::vector<t_mode>::const_iterator it = flags.begin(); it != flags.end(); ++it)
	{
		if (adding != it -> adding)
		{
			adding = it -> adding;
			modeString += adding ? '+' : '-';
		}
		modeString += it -> flag;
		if (!it -> arg.empty())
			args.push_back(it -> arg);
	}

	for (std::vector<std::string>::iterator it = args.begin(); it != args.end(); ++it)
		modeString += ' ' + *it;
	return (modeString);
}