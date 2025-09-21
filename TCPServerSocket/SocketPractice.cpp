// SocketPractice.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

#include <WinSock2.h>
#include <ws2tcpip.h>

#pragma comment(lib,"ws2_32.lib")



#include "TCPServerSocket.h"

int main()
{
    
    /*WSADATA wsadata;

    int res = WSAStartup( MAKEWORD(2, 2),&wsadata);

    
    if (res != 0) {
        std::cout << "WSAStartup failed: " << res << std::endl;
        return -1;
    }


    struct addrinfo hints;
    RtlZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    
    struct addrinfo* result = NULL;

    
    int addrres = getaddrinfo("127.0.0.1", "8080", &hints, &result);

    if (addrres == 0) {

        SOCKET serversocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
        std::cout << "Creating socket" << std::endl;
        if (serversocket == INVALID_SOCKET) {
            std::cout << "Creation of server socket failed: " << WSAGetLastError() << std::endl;
            freeaddrinfo(result);
            goto cleanup;
        }
        
        
        int bindres = bind(serversocket, result->ai_addr, (int) result->ai_addrlen);
       
        if (bindres == SOCKET_ERROR) {
            std::cout << "Socket bind failed: " << WSAGetLastError() << std::endl;
            freeaddrinfo(result);
            closesocket(serversocket);
            goto cleanup;


        }


        int listenres = listen(serversocket, 10);
        if (listenres != 0)
        {
            std::cout << "Listening failed : " << WSAGetLastError() << std::endl;
            freeaddrinfo(result);
            closesocket(serversocket);
        }
        sockaddr clientinfo;
        RtlZeroMemory(&clientinfo, sizeof(clientinfo));
        int addrlen = 0;
        SOCKET clientsocket = accept(serversocket, NULL, NULL);

        char buffer[512];
        int bytesreceived=recv(clientsocket, buffer, 512, 0);

        if (bytesreceived > 0) {

            std::cout << "Bytes received from the client: " << buffer << std::endl;

            // now lets send back the same content

            send(clientsocket, buffer, bytesreceived, 0);

        }

        closesocket(clientsocket);

        closesocket(serversocket);
        goto cleanup;

    }   
    

cleanup:
    WSACleanup();   */


    TCPServerSocket server = TCPServerSocket("127.0.0.1", "8080");

    if (server.init()) {
        if (server.start_listening(20)) {

            server.handle_connections_till_backlog();
        }
    }

    return 0;


}
