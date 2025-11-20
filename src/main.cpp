/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiah <rsiah@42singapore.sg>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 02:02:50 by mintan            #+#    #+#             */
/*   Updated: 2025/11/20 09:07:03 by rsiah            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
	try
	{
		validateInputs(argc, argv);
		set_signals();
		Server	ircserv(std::atoi(argv[1]), argv[2]);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
	
	return (0);
}
