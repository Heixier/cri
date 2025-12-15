#include "../incl/Definitions.hpp"
#include "../incl/Server.hpp"

volatile sig_atomic_t g_term = 0;
void set_stop(int signal) { (void)signal, g_term = 1; }

// Note that stuff like 123$?5 or 123$#5 will still work because of expansion
void	validate_port(const std::string port)
{
	unsigned short port_no;
	std::istringstream iss(port);

	iss >> port_no;
	if (iss.fail() || !iss.eof() || port_no < PORT_MIN)
		throw (std::runtime_error(ERR_INVALPORT));
}

void	validateInputs(int argc, char *argv[])
{
	if (argc != 3)
		throw (std::runtime_error(ERR_NOARG));
	validate_port(argv[1]);
}

void set_signals()
{
	std::signal(SIGPIPE, SIG_IGN);
	std::signal(SIGINT, set_stop);
	std::signal(SIGQUIT, set_stop);
}

int main(int argc, char *argv[])
{
	//clean up first and try to compile in the main branch first
	try
	{
		validateInputs(argc, argv);
		set_signals();
		std::cout << LIGHT_GREEN << "Server started! Please report any errors to " << UNDERLINE << 
		"noreply@cri.irc.net" << END << LIGHT_GREEN << " and we will get back to you as soon as possible 🙂\n" << END;
		Server	ircserv(std::atoi(argv[1]), argv[2]);
	}
	catch (const std::exception& e)
	{
		if (!g_term)
			std::cerr << RED << e.what() << END << '\n';
		else
			std::cerr << LIGHT_GREEN << "\nRajesh: I don't want to pretend to be a server anymore please let me go home\n" << END;
	}
	catch (...)
	{
		std::cerr << RED << "Unknown error\n" << END;
	}
	return (0);



}

// By the way this is me typing from one end of my screen to the end of my screen at home. I don't really know what to type here so I'm just going to start spamming the number 42 over and over again. Here goes: 42424242424242424242424242424242424242424242424242424242424242424242424242424242424242424242424242 And yes I still have the minimap open >
// And this is half my screen with everything open aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
