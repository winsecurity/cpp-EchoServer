


#include <iostream>
#include <WinSock2.h>

#include <WS2tcpip.h>

#include "TCPClientSocket.h"
#pragma comment(lib,"ws2_32.lib")

int TCPClientSocket::init(std::string ip, std::string port) {
	
	this->ip = ip; this->port = port;

	WSADATA wsadata;
	if (WSAStartup(MAKEWORD(2, 2), &wsadata) != 0) {
		std::cout << "WSAStartup failed: " << WSAGetLastError() << std::endl;
		return 0;
	}
	
	struct addrinfo hints; 
	RtlZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	int res = getaddrinfo(ip.c_str(), port.c_str(), &hints, &this->result);
	if (res != 0) {
		std::cout << "getaddinfo failed: " << WSAGetLastError() << std::endl;
		//freeaddrinfo(result);
		return 0;
	}

	this->clientsocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
	
	if (this->clientsocket == INVALID_SOCKET) {
		std::cout << "Creation of client socket failed: " << WSAGetLastError() << std::endl;
		return 0;
	}


	return 1; 
}


int TCPClientSocket::connect_to() {

	if (this->clientsocket == INVALID_SOCKET) {
		std::cout << "Invalid client socket, check previous init function for errors " << std::endl;
		return 0;
	}


	int res = connect(this->clientsocket, this->result->ai_addr, (int)this->result->ai_addrlen);
	if (res != 0) {
		std::cout << "Connecting to target failed: " << WSAGetLastError() << std::endl;
		return 0;
	}
	std::cout << "Connection to " << this->ip << ":" << this->port << " successful" << std::endl;

	return 1;
}

int TCPClientSocket::_send(char *buffer, int length) {
	
	int bytessent = send(this->clientsocket, buffer, length, 0);
	if (bytessent == 0) {
		std::cout << "Sending buffer failed: " << WSAGetLastError() << std::endl;
		return 0;
	}

	return bytessent;

}

int TCPClientSocket::_recv() {

	int bytesreceived = recv(this->clientsocket, this->recvbuffer, 1024, 0);
	
	if (bytesreceived == 0) {
		std::cout << "Receiving buffer failed: " << WSAGetLastError() << std::endl;
		return 0;
	}
	//std::cout << "Received from server: " << this->recvbuffer << std::endl;
	return bytesreceived;

}


char* TCPClientSocket::get_buffer() {
	return this->recvbuffer;
}









