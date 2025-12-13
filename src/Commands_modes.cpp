#include "../incl/Commands.hpp"
#include "../incl/Client.hpp"
#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"
#include "../incl/Channel.hpp"

// For future expandability
bool Commands::modeFlagNeedsArg(char flag) const
{
	const std::string flagsThatNeedArg = "o";
	return (flagsThatNeedArg.find(flag) != std::string::npos);
}

bool Commands::modeFlagMightNeedArg(char flag) const
{
	const std::string flagsThatMightNeedArg = "kl";
	return (flagsThatMightNeedArg.find(flag) != std::string::npos);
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
		else if (modeFlagNeedsArg(modeString[i]))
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
		else if (modeFlagMightNeedArg(modeString[i]))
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
