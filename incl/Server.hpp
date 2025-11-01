/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 14:26:11 by mintan            #+#    #+#             */
/*   Updated: 2025/11/01 16:10:46 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_H
# define SERVER_H

#include <iostream>
#include <string>

class Server
{
    public:
        Server(int port, std::string password);
        ~Server();

        
    
    private:
        /* Unused constructors and destructors */
        Server();
    
    
    
        int         _port;
        std::string _password;
};
#endif 