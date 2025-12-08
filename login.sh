#!/bin/bash

PROG="ircserv"
SERVER_IP="localhost"
PORT=8080
PASS="pass"
NAME="default"

if [ -z $1 ]; then
	echo "Usage: <pass>(mandatory) <name> <server_ip> <port>"
	exit
else
	PASS=$1
fi;

if ! [ -z $2 ]; then
	NAME="$2"
fi;

if ! [ -z $3 ] && ! [ -z $4 ]; then
	SERVER_IP="$3"
	PORT=$4
fi;

(
	echo -e "PASS $PASS
	USER $NAME $NAME $NAME $NAME
	NICK $NAME"
	cat
) | nc -C $SERVER_IP $PORT