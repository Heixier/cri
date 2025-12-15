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
		~Numerics();
		const std::string &getNumeric(int code);
		void respond(int fd, const std::string& customMsg);
		void respond(int fd, int code, const std::string& prepend);
		void respond(int fd, int code, const std::string& prepend, const std::string& append);

		void sendWelcome(int fd);
		// void sendJoin(); // NOT DONE ? UNNECESSARY?
		void sendNotice(int fd, const std::string& notice) const;

		void fatalUsernameError(int fd, const std::string& error); // Send message and set to dead
		void fatalPasswordError(int fd);
};

#endif
