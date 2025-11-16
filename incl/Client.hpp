/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 16:21:27 by mintan            #+#    #+#             */
/*   Updated: 2025/11/16 19:01:08 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_H
# define CLIENT_H

#include "Server.hpp"

class Client
{
    public:
        Client(); 
        ~Client();

        /* Setters */
        void    setSockfd(int fd);

        /* Getters */
        struct sockaddr_in* getCliAddr();





    private:
        int                 _sockfd;
        struct sockaddr_in	_cliAddr;
        //probably have some sort of timer to check for timeout
        

    



    
};





#endif