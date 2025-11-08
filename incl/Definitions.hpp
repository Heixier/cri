/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Definitions.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mintan <mintan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 02:02:00 by mintan            #+#    #+#             */
/*   Updated: 2025/11/08 18:06:58 by mintan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <cstring>


#define ERR_NOARG "[ERROR] This programme must be run with 2 input arguments"
#define ERR_INVALPORT "[ERROR] The provided port number is invalid"
#define ERR_SOCKCREATEFAILED "[ERROR] Socket creation failed: "
#define ERR_SOCKOPTFAILED "[ERROR] Set socket options failed: "
#define ERR_SOCKBINDFAILED "[ERROR] Socket binding to address failed: "
#define ERR_SOCKLISTENFAILED "[ERROR] Mark socket for listening failed: "
#define ERR_SOCKSETNONBLOCKFAILED "[ERROR] Set socket as non-blocking failed: "




#define PORT_MIN 1
#define PORT_MAX 65535
