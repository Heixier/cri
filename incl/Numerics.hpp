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
		void respond(int fd, int code, const std::string& prepend);
		void respond(int fd, int code, const std::string& prepend, const std::string& append);

		void sendWelcome(int fd);
		// void sendJoin(); // NOT DONE
		// void sendError(); // NOT DONE
		// ETC
};

#endif
