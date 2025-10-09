/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   socketstest.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 11:32:40 by mintan            #+#    #+#             */
/*   Updated: 2025/10/09 12:45:49 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <iostream>
#include <string>
#include <cstddef>







int main(void)
{
    int sockFD;
    int bindResult;
    int listenResult;
    int clientSocketFD;

    sockFD = socket(AF_INET, SOCK_STREAM, 0);
    std::cout << "Created Socket FD: " << sockFD << std::endl;

    //just try first, come back later
    int yes = 1;
    setsockopt(sockFD, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    //setup structure for bind(), read more later
    struct sockaddr_in  serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);   //check the port later
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bindResult = bind(sockFD, (const struct sockaddr*)&serverAddress, sizeof(serverAddress));
    std::cout << "Bind result: " << bindResult << std::endl;

    //listen for incoming connection requests
    listenResult = listen(sockFD, 42);
    std::cout << "Listen result: " << listenResult << std::endl;

    //extract the first client request from the backlog
    clientSocketFD = accept(sockFD, NULL, NULL);
    std::cout << "Client socket FD: " << clientSocketFD << std::endl;

    


    

    

    
    
    
    return(0);    
}