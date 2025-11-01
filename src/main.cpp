/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 14:33:14 by mintan            #+#    #+#             */
/*   Updated: 2025/11/01 15:47:41 by mintan           ###   ########.fr       */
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

bool    isValidPort(const std::string port)
{
    int portNo;
    
    if (isInt(port))
    {
        portNo = std::atoi(port.c_str());
        return (portNo >= PORT_MIN && portNo <= PORT_MAX);
    }
    // return (true);  //check that port is within the port limits
    return (false);
}






void    validateInputs(int argc, char *argv[])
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
    

    std::cout << "Password: " << argv[2] << std::endl;
}



int main(int argc, char *argv[])
{
    validateInputs(argc, argv);
    

    Server  ircserv;

    return (0);
}