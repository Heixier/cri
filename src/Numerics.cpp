#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"
#include "../incl/Server.hpp"

Numerics::Numerics(Server& server): _server(server)
{
	// <client> stands for nickname. or * if no nickname is provided
	_code[401] = "No such nick/channel"; // ERR_NOSUCHNICK - <client> <nickname> :
	_code[403] = "No such channel"; // ERR_NOSUCHCHANNEL - <client> <channel> :
	_code[404] = "Cannot send to channel"; // ERR_CANNOTSENDTOCHAN - <client> <channel> :
	_code[411] = "No recipient given (PRIVMSG)"; // ERR_NORECIPIENT - <client> : <msg> (<command>)
	_code[412] = "No text to send"; // ERR_NOTEXTTOSEND - <client> :
	_code[417] = "Input line was too long"; // ERR_INPUTTOOLONG - <client> :
	_code[421] = "Unknown command"; // ERR_UNKNOWNCOMMAND - <client> <command> :msg goes after the colon
	_code[422] = "No MOTD file found"; // ERR_NOMOTD - <client> :
	_code[431] = "No nickname given"; // ERR_NONICKNAMEGIVEN - <client> :
	_code[432] = "Erroneous nickname"; // ERR_ERRONEUSNICKNAME - <client> <nick> :
	_code[433] = "Nickname is already in use"; // ERR_NICKNAMEINUSE - <client> <nick> :
	_code[441] = "They aren't on that channel"; // ERR_USERNOTINCHANNEL - <client> <nick> <channel> :
	_code[442] = "You're not on that channel"; // ERR_NOTONCHANNEL - <client> <channel> :
	_code[443] = "is already on channel"; // ERR_USERONCHANNEL - <client> <nick> <channel> :
	_code[451] = "You have not registered"; // ERR_NOTREGISTERED - <client> :
	_code[461] = "Not enough parameters"; // ERR_NEEDMOREPARAMS - <client> <command> :
	_code[462] = "You may not reregister"; // ERR_ALREADYREGISTERED - <client> :
	_code[464] = "Password incorrect"; // ERR_PASSWDMISMATCH - <client> :
	_code[471] = "Cannot join channel (+l)"; // ERR_CHANNELISFULL - <client> <channel> :
	_code[472] = "is unknown mode char to me"; // ERR_UNKNOWNMODE - <client> <modechar> : 
	_code[473] = "Cannot join channel (+i)"; // ERR_INVITEONLYCHAN - <client>  <channel> :
	_code[475] = "Cannot join channel (+k)"; // ERR_BADCHANNELKEY - <client> <channel> :
	_code[482] = "You're not channel operator"; // ERR_CHANOPRIVSNEEDED - <client> <channel> :
	_code[525] = "Key is not well-formed"; // ERR_INVALIDKEY - <client> <target_chan> :

	// 324
	// 331
	// 332
	// 353
	// 366

	// Registration
	_code[001] = "Welcome to the CRI.chat Internet Relay Chat Network!";
	_code[002] = "Your host is";
	// 002
	// 003
	// 004
	_code[005] = "CHANMODES=itkol NICKLEN=9 CHANNELLEN=50 TOPICLEN=390 :are supported by this fake server";
	// 251 and 255 handled in sendWelcome();

}

void Numerics::sendWelcome(int fd)
{
	Client& newcomer = _server.getClient(fd);
	const std::string clientNick = newcomer.getNickname();
	const std::string clientInfo = newcomer.getUsername() + '@' + newcomer.getIPAddr();
	
	respond(fd, 001, clientNick, clientInfo);
	respond(fd, 001, clientNick, SERVER_NAME);
	
}

// Respond to one client
void Numerics::respond(int fd, int code, const std::string& prepend)
{
	std::ostringstream oss;
	
	oss << ':' << SERVER_NAME << ' ' << code << ' ' << prepend << " :" << _code[code] << "\r\n";
	_server.getClient(fd).addToSendBuffer(oss.str());
}

// Respond to one client
void Numerics::respond(int fd, int code, const std::string& prepend, const std::string& append)
{
	std::ostringstream oss;
	
	oss << ':' << SERVER_NAME << ' ' << code << ' ' << prepend << " :" << _code[code] << ' ' << append << "\r\n";
	_server.getClient(fd).addToSendBuffer(oss.str());
}


const std::string &Numerics::getNumeric(int code)
{
	return (_code[code]);
}