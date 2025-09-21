#pragma once



#include <WinSock2.h>

#include <WS2tcpip.h>


class TCPClientSocket {

	std::string ip;
	std::string port;
	struct addrinfo* result;
	SOCKET clientsocket;
	char recvbuffer[1024];

public:	
	int init(std::string ip, std::string port);
	int connect_to();	
	int _send(char *, int);
	int _recv();
	char* get_buffer();


	~TCPClientSocket() {
		if (this->clientsocket != INVALID_SOCKET) {
			closesocket(this->clientsocket);
		}
		freeaddrinfo(result);
		WSACleanup();
	}

};




