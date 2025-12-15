#include "../incl/Definitions.hpp"
#include "../incl/Server.hpp"

volatile sig_atomic_t g_term = 0;
// void set_stop(int signal)
// {
// 	 (void)signal;
// 	 g_term = 1;
// }

void	signalHandler(int signal)
{
	std::cerr << LIGHT_GREEN << "\nRajesh: I don't want to pretend to be a server anymore please let me go home\n" << END;
	if (signal == SIGINT || SIGQUIT)
		g_term = 1;
	if (Server::instance)
		Server::instance->shutdown();
	exit (0);
}

/* Description: Sets up the signal handler using sigaction. Declares the
   sigaction structure that contains the following members:
	- sa_handler: points to the signal handler function
	- sa_mask: a set of signals to be blocked during the execution of the
	  handler
   The signal handler is registered using the sigaction()
*/

void	initSignalHandler(void (*func)(int))
{
	struct sigaction	action;

	action.sa_handler = func;
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0;
	if (sigaction(SIGINT, &action, NULL) == -1)
	{
		std::cerr << RED << ERR_SIGACTION << END << '\n';
		std::cerr << RED << std::strerror(errno) << std::endl;
		exit (EXIT_FAILURE);
	}
	if (sigaction(SIGQUIT, &action, NULL) == -1)
	{
		std::cerr << RED << ERR_SIGACTION << END << '\n';
		std::cerr << RED << std::strerror(errno) << std::endl;
		exit (EXIT_FAILURE);
	}
}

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

// void set_signals()
// {
// std::signal(SIGPIPE, SIG_IGN);
// 	std::signal(SIGINT, set_stop);
// 	std::signal(SIGQUIT, set_stop);
// }

int main(int argc, char *argv[])
{
	try
	{
		initSignalHandler(&signalHandler);
		validateInputs(argc, argv);
		// set_signals();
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
