
#include <WinSock2.h>

#include <WS2tcpip.h>
#include <iostream>
#include "TCPServerSocket.h"

int TCPServerSocket::init() {

	WSADATA wsadata;
	if (WSAStartup(MAKEWORD(2, 2), &wsadata) != 0) {
		std::cout << "WSAStartup Failed: " << WSAGetLastError() << std::endl;
		return 0;
	}

	struct addrinfo hints;
	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;


	if (getaddrinfo(this->ip.c_str(), this->port.c_str(), &hints, &result) != 0) {
		std::cout << "getaddrinfo failed: " << WSAGetLastError() << std::endl;
		goto cleanup_error;
	}
	
		

	this->serversocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);

	if (this->serversocket == INVALID_SOCKET) {
		std::cout << "Creation of server socket failed: {}" << std::endl;
		goto cleanup_error;
	}


	if (bind(serversocket, result->ai_addr, (int)result->ai_addrlen) != 0) {
		std::cout << "Binding error: " << WSAGetLastError() << std::endl;
		goto cleanup_error;
	}

	return 1;


cleanup_error:
	WSACleanup();
	return 0;

}


int TCPServerSocket::start_listening(int nconnections) {

	if (this->serversocket == INVALID_SOCKET) {
		std::cout << "Invalid server socket" << std::endl;
		return 0;
	}

	int listenres = listen(this->serversocket, nconnections);
	if (listenres != 0) {
		std::cout << "Server socket listening failed: " << std::endl;
		return 0;
	}

	this->numberofconnectionstoaccept = nconnections;
	return 1;


}




void TCPServerSocket::handle_connections() {

	SOCKET clientsocket = accept(this->serversocket, NULL, NULL);
	//this->numberofconnectionstoaccept -= 1;
	if (clientsocket == INVALID_SOCKET) {
		std::cout << "Accepting connection failed: " << WSAGetLastError() << std::endl;

	}
	else {

		this->client_handler(clientsocket);

		closesocket(clientsocket);
	}

}


void TCPServerSocket::handle_connections_till_backlog() {

	while (this->numberofconnectionstoaccept > 0) {
		sockaddr clientaddr;
		//ZeroMemory(&clientaddr, sizeof(clientaddr));
	
		int clientbytes = sizeof(clientaddr);
		SOCKET clientsocket = accept(this->serversocket, & clientaddr, &clientbytes);

		this->numberofconnectionstoaccept -= 1;
		if (clientsocket == INVALID_SOCKET) {
			std::cout << "Accepting connection failed: " << WSAGetLastError() << std::endl;

		}
		else {
			char clientname[512];
			char clientport[512];
			int res = getnameinfo( & clientaddr, clientbytes, (PCHAR)&clientname, 512, (PCHAR)&clientport, 512, 0);
			
			if (res == 0) {
				std::cout << "Client connected: " << clientname << ":" << clientport << std::endl;
			}
			else {
				std::cout << "getnameinfo failed: " << WSAGetLastError() << std::endl;
			}
			
			this->client_handler(clientsocket);

			closesocket(clientsocket);
		}
	}
	
	

}



void TCPServerSocket::client_handler(SOCKET clientsocket) {

	char buffer[512]{ 0 };

	int bytesreceived = recv(clientsocket, buffer, 512, 0);

	std::cout << "Number of bytes received: " << bytesreceived << std::endl;
	std::cout << "Received from server: " << buffer << std::endl;

	send(clientsocket, buffer, bytesreceived, 0);



}



