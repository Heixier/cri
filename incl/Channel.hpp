/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiah <rsiah@42singapore.sg>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 02:02:10 by mintan            #+#    #+#             */
/*   Updated: 2025/11/25 17:20:25 by rsiah            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "Server.hpp"
#include "Client.hpp"
#include "Definitions.hpp"

class Channel
{
	private:
		std::string	_name;
		std::string	_topic;
		std::string	_key;
		int			_userLimit;
		bool		_inviteOnly;
		bool		_topicRestricted;
		std::vector<Client> _members;
		std::vector<std::string> invited;
		std::vector<Client> _operators; // Can use std::set as well

		
	public:
		Channel(const std::string& name);
		~Channel();
};

#endif