/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:28:18 by mintan            #+#    #+#             */
/*   Updated: 2025/11/17 13:33:24 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_H
# define CLIENT_H

#include "Server.hpp"
#include "Definitions.hpp"


class Client
{
	public:
		Client();
		~Client();

		/* Setters */
		void				setSockfd(int fd);

		/* Getters */
		struct sockaddr_in*	getCliAddr();
		socklen_t*			getCliAddrSz();






	private:
		int					_sockfd;
		struct sockaddr_in	_cliAddr;
		socklen_t			_cliAddrSz;
		//probably have some sort of timer to check for timeout







};





#endif
