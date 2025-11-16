/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 17:23:18 by mintan            #+#    #+#             */
/*   Updated: 2025/11/16 19:01:37 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incl/Client.hpp"

/* Constructors and Destructor */
Client::Client(): _sockfd(-1)
{
    std::cout << "Creating client" << std::endl;
    return;
}

Client::~Client()
{
    if (this->_sockfd != -1)
        close (this->_sockfd);
    return;
}

/* Setters */
void    Client::setSockfd(int fd)
{
    this->_sockfd = fd;
}

/* Getters */
struct sockaddr_in*  Client::getCliAddr()
{
    return (&(this->_cliAddr));
}