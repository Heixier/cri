/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 14:43:26 by mintan            #+#    #+#             */
/*   Updated: 2025/11/01 16:07:47 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Server.hpp"

/* Constructors and Destructor */
Server::Server(int port, std::string password): 
    _port(port), _password(password)
{
    return;
}

Server::~Server()
{
    std::cout << "Destroying server obj" << std::endl;
    return;
}

