#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include "Server.hpp"
#include "Client.hpp"
#include "Definitions.hpp"

class Commands
{
	private:
		Server& _server;
	public:
		Commands(Server server);

		void _handleCommand(const std::string& msg, Client& client);
};

#endif