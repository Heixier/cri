/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   socketstest.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 11:32:40 by mintan            #+#    #+#             */
/*   Updated: 2025/10/09 11:40:01 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/socket.h>
#include <iostream>
#include <string>


int main(void)
{
    int sockFD;
    int sockFD1;


    sockFD = socket(AF_INET, SOCK_STREAM, 0);
    std::cout << "Created Socket FD: " << sockFD << std::endl;

    sockFD1 = socket(AF_INET, SOCK_STREAM, 0);
    std::cout << "Created Socket FD 1: " << sockFD1 << std::endl;
    
    
    return(0);    
}