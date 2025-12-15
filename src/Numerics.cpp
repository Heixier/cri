#include "../incl/Numerics.hpp"
#include "../incl/Definitions.hpp"
#include "../incl/Server.hpp"

Numerics::Numerics(Server& server): _server(server)
{
	// <client> stands for nickname. or * if no nickname is provided
	_code[401] = "No such nick/channel"; // ERR_NOSUCHNICK - <client> <nickname> :
	_code[402] = "No such server"; // ERR_NOSUCHSERVER - <client> <server_name> :
	_code[403] = "No such channel"; // ERR_NOSUCHCHANNEL - <client> <channel> :
	_code[404] = "Cannot send to channel"; // ERR_CANNOTSENDTOCHAN - <client> <channel> :
	_code[410] = "Invalid CAP command"; // <client> <command>
	_code[411] = "No recipient given (PRIVMSG)"; // ERR_NORECIPIENT - <client> : <msg> (<command>)
	_code[412] = "No text to send"; // ERR_NOTEXTTOSEND - <client> :
	_code[417] = "Input line was too long"; // ERR_INPUTTOOLONG - <client> :
	_code[421] = "Unknown command"; // ERR_UNKNOWNCOMMAND - <client> <command> :msg goes after the colon
	_code[422] = "MOTD file could not be loaded due to insufficient funds"; // ERR_NOMOTD - <client> :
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
	_code[501] = "Unknown MODE flag"; // ERR_UMODEUNKNOWNFLAG - <client> :
	_code[502] = "Cant change mode for other users"; // ERRUSERSDONTMATCH - <client> :
	_code[525] = "Key is not well-formed"; // ERR_INVALIDKEY - <client> <target_chan> :

	_code[315] = "End of WHO list";
	_code[318] = "End of WHOIS list";
	// 324 RPL_CHANNELMODEIS handled in MODE
	_code[331] = "No topic is set"; // RPL_NOTPIC - <client> <channel> :
	// 332 and 333 handled in Channel::changeTopic()

	// 353 Handled manually
	_code[366] = "End of /NAMES list";
	_code[368] = "End of channel ban list";

	// Welcome
	_code[001] = "Welcome to the CRI.chat Internet Relay Chat Network!";
	_code[002] = "Your host is";
	_code[003] = "This server was created";
	//004 005 251 255 handled separately in sendWelcome();
}

Numerics::~Numerics() { return; }

const std::string &Numerics::getNumeric(int code)
{
	return (_code[code]);
}

void Numerics::respond(int fd, const std::string& customMsg)
{
	std::ostringstream oss;

	oss << SERVER_PREPEND << customMsg;
	_server.getClient(fd).addToSendBuffer(oss.str());
}

// Respond to one client
void Numerics::respond(int fd, int code, const std::string& prepend)
{
	std::ostringstream oss;

	oss << SERVER_PREPEND << std::setfill('0') << std::setw(3) << code << ' ' << prepend << " :" << _code[code];
	_server.getClient(fd).addToSendBuffer(oss.str());
}

void Numerics::respond(int fd, int code, const std::string& prepend, const std::string& append)
{
	std::ostringstream oss;

	oss << SERVER_PREPEND << std::setfill('0') << std::setw(3) << code << ' ' << prepend << " :" << _code[code] << ' ' << append;
	_server.getClient(fd).addToSendBuffer(oss.str());
}

void Numerics::sendWelcome(int fd)
{
	Client& newcomer = _server.getClient(fd);
	const std::string clientNick = newcomer.getNickname();

	respond(fd, 001, clientNick, newcomer.getNickMask());
	respond(fd, 002, clientNick, SERVER_NAME); // KIV
	respond(fd, 003, clientNick, _server.getTimeCreated());

	// 004 RPL_MYINFO <client> <server_name> <version> <client_modes> <channel_modes> <channel_modes_with_params>
	std::ostringstream myInfo;
	myInfo << ':' << SERVER_NAME << " 004 " << clientNick << ' ' << SERVER_NAME << " pre-alpha i itkol kol";
	_server.getClient(fd).addToSendBuffer(myInfo.str());

	// 005 RPL_ISUPPORT
	std::ostringstream iSupport;
	iSupport << ':' << SERVER_NAME << " 005 " << clientNick << " CHANMODES=,,kl,it MODES=6 CHANTYPES=# NICKLEN=9 USERLEN=9 CHANNELLEN=50 TOPICLEN=390 TARGMAX=NAMES:4,JOIN:4,PART:4,KICK:4,PRIVMSG:4 :are supported by this free server";
	_server.getClient(fd).addToSendBuffer(iSupport.str());

	// 251 RPL_LUSERCLIENT
	std::ostringstream lUserClient;
	lUserClient << ':' << SERVER_NAME << " 251 " << clientNick << " :There are " << _server.getUserCount() << " users and 0 invisible on 1 servers";
	_server.getClient(fd).addToSendBuffer(lUserClient.str());

	// 255 RPL_LUSERME
	std::ostringstream lUserMe;
	lUserMe << ':' << SERVER_NAME << " 255 " << clientNick << " :I have " << _server.getUserCount() << " clients and 1 servers";
	_server.getClient(fd).addToSendBuffer(lUserMe.str());

	// No MOTD hehe
	respond(fd, 422, clientNick);

	std::ostringstream mode;
	mode << ':' << clientNick << " MODE " << clientNick << ":";
	_server.getClient(fd).addToSendBuffer(mode.str());

}

void Numerics::sendNotice(int fd, const std::string& notice) const
{
	Client& target = _server.getClient(fd);
	std::ostringstream oss;

	oss << ':' << SERVER_NAME << " NOTICE " << target.getNickname() << " :*** " << notice;
	target.addToSendBuffer(oss.str());
}

void Numerics::fatalUsernameError(int fd, const std::string& username)
{
	Client& target = _server.getClient(fd);
	std::ostringstream oss;

	oss << "ERROR :Closing Link: " << target.getIPAddr() << " (Invalid username [" << username << "])";
	target.addToSendBuffer(oss.str());
	target.die();
}

void Numerics::fatalPasswordError(int fd)
{
	Client& target = _server.getClient(fd);
	std::ostringstream oss;

	oss << "ERROR :Closing Link: " << target.getIPAddr() << " (Invalid password)";
	target.addToSendBuffer(oss.str());
	target.die();
}
