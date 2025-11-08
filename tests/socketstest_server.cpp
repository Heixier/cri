/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   socketstest_server.cpp                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 15:09:45 by mintan            #+#    #+#             */
/*   Updated: 2025/11/08 18:11:54 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <iostream>
#include <string>
#include <cstddef>
#include <fcntl.h>

int main(void)
{
	int	serverSockFD;
	int	bindResult;
	int	listenResult;
	int	clientSocketFD;
	int	recvResult;

	char	buff[1024] = {0};

	serverSockFD = socket(AF_INET, SOCK_STREAM, 0);


	std::cout << "Created Socket FD: " << serverSockFD << std::endl;

	//just try first, come back later
	int yes = 1;
	setsockopt(serverSockFD, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

	//setup structure for bind(), read more later
	struct sockaddr_in  serverAddress;
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(8080);   //check the port later
	serverAddress.sin_addr.s_addr = INADDR_ANY;

	bindResult = bind(serverSockFD, (const struct sockaddr*)&serverAddress, sizeof(serverAddress));
	std::cout << "Bind result: " << bindResult << std::endl;

	//listen for incoming connection requests
	listenResult = listen(serverSockFD, 42);
	std::cout << "Listen result: " << listenResult << std::endl;

	// fcntl(serverSockFD, F_SETFL, O_NONBLOCK);	//without this, the socket FD will be blocking, will wait until something is received


	//extract the first client request from the backlog
	clientSocketFD = accept(serverSockFD, NULL, NULL);
	std::cout << "Client socket FD: " << clientSocketFD << std::endl;

	fcntl(serverSockFD, F_SETFL, O_NONBLOCK);	//without this, the socket FD will be blocking, will wait until something is received
	

	//receive
	recvResult = recv(clientSocketFD, buff, sizeof(buff), 0);
	std::cout << "Received message:\n" << buff << std::endl;

	//close
	close(serverSockFD);









	return(0);
}
