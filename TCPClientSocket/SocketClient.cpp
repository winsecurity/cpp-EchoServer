
// SocketClient.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include "TCPClientSocket.h"

int main()
{
   
	/*WSADATA wsadata{0};
	int res = WSAStartup(MAKEWORD(2, 2), &wsadata);

	if (res != 0) {
		std::cout << "WSAStartup failed: " << WSAGetLastError() << std::endl;
		return -1;
	}

	struct addrinfo hints;
	RtlZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	struct addrinfo* result;
	int res2 = getaddrinfo("127.0.0.1", "8080", &hints, &result);
	if (res2 == 0) {

		SOCKET clientsocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);

		if (clientsocket == INVALID_SOCKET) {
			std::cout << "Client socket creation failed: " << WSAGetLastError() << std::endl;
			goto cleanup;

		}

		int connectres = connect(clientsocket, result->ai_addr, (int)result->ai_addrlen);
		if (connectres != 0) {
			std::cout << "Connection failed: " << WSAGetLastError() << std::endl;
			closesocket(clientsocket);
			goto cleanup;
		}


		char buffer[] = { 'N','i','K','h',0 };
		int sentbytes = send(clientsocket, buffer, 5, 0);
		if (sentbytes > 0) {

			int receivedbytes = recv(clientsocket, buffer, 5, 0);

			std::cout << "Received from server: " << buffer << std::endl;

			closesocket(clientsocket);
			goto cleanup;
		}


	}

cleanup:
	freeaddrinfo(result);
	WSACleanup();

	return 0;*/

	TCPClientSocket client;
	if (client.init("127.0.0.1", "8080")) {
		if (client.connect_to()) {

			
			std::string userinput;
			std::cout << "Enter something to send to server: ";
			
			std::getline(std::cin, userinput);
			
			


			client._send((char*)userinput.c_str(), userinput.length());

			char buffer2 = client._recv();
			std::cout << "Received from server: " << client.get_buffer() << std::endl;

		}
	}
	
	

	return 0;
}

