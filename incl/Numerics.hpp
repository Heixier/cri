#ifndef NUMERICS_HPP
#define NUMERICS_HPP

#include "Server.hpp"
#include "Definitions.hpp"

class Numerics
{
	private:
		Server& _server;
		std::map<int, std::string> _numerics;

	public:
		Numerics(Server& server);

		void sendMOTD(); // NOT DONE
		void sendWelcome(); // NOT DONE
		void sendJoin(); // NOT DONE
		void sendError(); // NOT DONE
		// ETC
};

#endif
