#pragma once

#include<iostream>


class TCPServerSocket {

	std::string ip;
	std::string port;
	SOCKET serversocket;
	struct addrinfo* result;
	int numberofconnectionstoaccept;

public:
	TCPServerSocket(std::string ip, std::string port) {
		this->ip = ip; this->port = port;
	}

	int init();
	int start_listening(int );
	void handle_connections();
	void handle_connections_till_backlog();
	void client_handler(SOCKET);

	~TCPServerSocket() {
		freeaddrinfo(result);
		if (this->serversocket != INVALID_SOCKET) {
			closesocket(serversocket);
		}
	}

};
