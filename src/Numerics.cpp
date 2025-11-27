#include "../incl/Numerics.hpp"

Numerics::Numerics(Server& server): _server(server)
{
	// wait can we just make a vector or something and use the number as the index?


	_errors.insert(std::make_pair(401, "No such nick/channel")); // ERR_NOSUCHNICK - <client> <nickname> :
	_errors.insert(std::make_pair(403, "No such channel")); // ERR_NOSUCHCHANNEL - <client> <channel> :
	_errors.insert(std::make_pair(404, "Cannot send to channel")); // ERR_CANNOTSENDTOCHAN - <client> <channel> :
	_errors.insert(std::make_pair(411, "No recipient given")); // ERR_NORECIPIENT - <client> : <msg> (<command>)
	_errors.insert(std::make_pair(412, "No text to send")); // ERR_NOTEXTTOSEND - <client> :
	_errors.insert(std::make_pair(417, "Input line was too long")); // ERR_INPUTTOOLONG - <client> :
	_errors.insert(std::make_pair(421, "Unknown command")); // ERR_UNKNOWNCOMMAND - <client> <command> :msg goes after the colon
	_errors.insert(std::make_pair(422, "No MOTD file found")); // ERR_NOMOTD - <client> :
	_errors.insert(std::make_pair(431, "No nickname given")); // ERR_NONICKNAMEGIVEN - <client> :
	_errors.insert(std::make_pair(432, "Erroneous nickname")); // ERR_ERRONEUSNICKNAME - <client> <nick> :
	_errors.insert(std::make_pair(433, "Nickname is already in use")); // ERR_NICKNAMEINUSE - <client> <nick> :
	_errors.insert(std::make_pair(441, "They aren't on that channel")); // ERR_USERNOTINCHANNEL - <client> <nick> <channel> :
	_errors.insert(std::make_pair(442, "You're not on that channel")); // ERR_NOTONCHANNEL - <client> <channel> :
	_errors.insert(std::make_pair(443, "is already on channel")); // ERR_USERONCHANNEL - <client> <nick> <channel> :
	_errors.insert(std::make_pair(451, "You have not registered")); // ERR_NOTREGISTERED - <client> :
	_errors.insert(std::make_pair(461, "Not enough parameters")); // ERR_NEEDMOREPARAMS - <client> <command> :
	_errors.insert(std::make_pair(462, "You may not reregister")); // ERR_ALREADYREGISTERED - <client> :
	_errors.insert(std::make_pair(464, "Password incorrect")); // ERR_PASSWDMISMATCH - <client> :
	_errors.insert(std::make_pair(471, "Cannot join channel (+l)")); // ERR_CHANNELISFULL - <client> <channel> :
	_errors.insert(std::make_pair(472, "is unknown mode char to me")); // ERR_UNKNOWNMODE - <client> <modechar> : 
	_errors.insert(std::make_pair(473, "Cannot join channel (+i)")); // ERR_INVITEONLYCHAN - <client>  <channel> :
	_errors.insert(std::make_pair(475, "Cannot join channel (+k)")); // ERR_BADCHANNELKEY - <client> <channel> :
	_errors.insert(std::make_pair(482, "You're not channel operator")); // ERR_CHANOPRIVSNEEDED - <client> <channel> :
	_errors.insert(std::make_pair(525, "Key is not well-formed")); // ERR_INVALIDKEY - <client> <target_chan> :


	// 324
	// 331
	// 332
	// 353
	// 366

	// 001
	// 002
	// 003
	/// 004
	// 005?
}