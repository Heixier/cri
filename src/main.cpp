/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 02:02:50 by mintan            #+#    #+#             */
/*   Updated: 2025/11/18 17:23:46 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Definitions.hpp"
#include "../incl/Server.hpp"

bool	withinIntLimits(const std::string &input)
{
	long	inputLong;

	inputLong = std::atol(input.c_str());
	if (inputLong > INT_MAX || inputLong < INT_MIN)
		return (false);
	return(true);
}

bool	isInt(const std::string &input)
{
	for (unsigned int i = 0; i < input.length(); ++i)
	{
		if (i == 0 && static_cast<char>(input[i]) == '-')
			continue;
		if (!std::isdigit(static_cast<int>(input[i])))
			return (false);
	}
	return (withinIntLimits(input));
}

bool	isValidPort(const std::string port)
{
	int portNo;

	if (isInt(port))
	{
		portNo = std::atoi(port.c_str());
		return (portNo >= PORT_MIN && portNo <= PORT_MAX);
	}
	return (false);
}

volatile sig_atomic_t g_term = 0;
void set_stop(int signal) { (void)signal, g_term = 1; }


void	validateInputs(int argc, char *argv[])
{

	if (argc != 3)
	{
		std::cerr << ERR_NOARG << std::endl;
		exit (EXIT_FAILURE);
	}
	if (!isValidPort(argv[1]))
	{
		std::cerr << ERR_INVALPORT << std::endl;
		exit (EXIT_FAILURE);
	}
}



int main(int argc, char *argv[])
{

	validateInputs(argc, argv);

	std::signal(SIGPIPE, SIG_IGN);
	std::signal(SIGINT, set_stop);
	std::signal(SIGQUIT, set_stop);

	std::cout << "Global signal from main: " << gSigStat << std::endl;
	try
	{
		Server	ircserv(std::atoi(argv[1]), argv[2]);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}





	return (0);
}
