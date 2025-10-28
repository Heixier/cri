/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   socketstest_client.cpp                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 11:32:40 by mintan            #+#    #+#             */
/*   Updated: 2025/10/28 17:58:28 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <iostream>
#include <string>
#include <cstddef>

int main(void)
{
    int     clientSockFD;
    int     connectResult;
    int     sendResult;

    std::string msg = "Connect this!";
    
    clientSockFD = socket(AF_INET, SOCK_STREAM, 0);
    std::cout << "Created Socket FD: " << clientSockFD << std::endl;

    //setup structure for server address
    struct sockaddr_in  serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);   //check the port later
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    //connect to server
    connectResult = connect(clientSockFD, (struct sockaddr*)&serverAddress, sizeof(serverAddress));
    std::cout << "Connect result: " << connectResult << std::endl;

    //send message
    // sendResult = send(clientSockFD, msg.c_str(), msg.length(), 0);
    write(clientSockFD, "tis", 3);

    //close
    close(clientSockFD);   


    

    

    
    
    
    return(0);    
}