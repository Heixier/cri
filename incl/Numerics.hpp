#ifndef NUMERICS_HPP
#define NUMERICS_HPP

class Server;

#include "Definitions.hpp"
#include <map>
#include <string>

class Numerics
{
	private:
		Server& _server;
		std::map<int, std::string> _code;

	public:
		Numerics(Server& server);
		const std::string &getNumeric(int code);
		void send(int fd, int code, const std::vector<std::string>& message);


		// void sendMOTD(); // NOT DONE
		// void sendWelcome(); // NOT DONE
		// void sendJoin(); // NOT DONE
		// void sendError(); // NOT DONE
		// ETC
};

#endif
