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
		std::map<int, std::string> _errors;

	public:
		Numerics(Server& server);

		void sendMOTD(); // NOT DONE
		void sendWelcome(); // NOT DONE
		void sendJoin(); // NOT DONE
		void sendError(); // NOT DONE
		// ETC
};

#endif
