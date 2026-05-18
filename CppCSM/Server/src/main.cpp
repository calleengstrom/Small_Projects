#include <iostream>
#include <ws2tcpip.h>
#include <thread>
#include <algorithm>
#include <sstream>
#include <stdio.h>
#include <bits/stdc++.h>
#pragma comment(lib, "ws2_32.lib")
void handle_client(SOCKET clientSocket, sockaddr_in client);
int main(void)
{

    // init win ock
    WSADATA wsaData;
    int wsok = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (wsok != 0)
    {
        std::cerr << "[error] WSAStartup failed\n";
        WSACleanup();
    }

    // Create a socket
    SOCKET listeningSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listeningSocket == INVALID_SOCKET)
    {
        std::cerr << "Cant create socket !\n";
        closesocket(listeningSocket);
        WSACleanup();
    }

    // Bind the ip adress and port to a socket
    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(44332);
    InetPtonA(AF_INET, "192.168.0.192", &server.sin_addr.S_un.S_addr);

    if (bind(listeningSocket, (sockaddr *)&server, sizeof(server)) == SOCKET_ERROR)
    {
        std::cout << "Bind Failed " << std::endl;
        closesocket(listeningSocket);
        WSACleanup();
    }

    if (listen(listeningSocket, SOMAXCONN) == SOCKET_ERROR)
    {
        std::cout << "listen socket Failed " << std::endl;
        closesocket(listeningSocket);
        WSACleanup();
    }
    std::cout << "Socket set up done!\nWaiting for client" << std::endl;
    sockaddr_in client;
    int clientSize = sizeof(client);
    SOCKET clientSocket;
    while (true)
    {
        clientSocket = accept(listeningSocket, (sockaddr *)&client, &clientSize);
        if (clientSocket == INVALID_SOCKET)
        {
            std::cerr << "Client socked failed!" << WSAGetLastError() << "\r\n";
            break;
        }
        else
        {
            std::cout << "Client connected" << std::endl;
            auto clientCopy = client;
            std::thread clientThread(handle_client, clientSocket, clientCopy);
            clientThread.detach();
        }
    }

    closesocket(clientSocket);
    closesocket(listeningSocket);
    WSACleanup();
    return 1;
}

void handle_client(SOCKET clientSocket, sockaddr_in client)
{

    char host[NI_MAXHOST];
    char service[NI_MAXHOST];

    ZeroMemory(host, NI_MAXHOST);
    ZeroMemory(service, NI_MAXSERV);

    if (getnameinfo((sockaddr *)&client, sizeof(client), host, NI_MAXHOST, service, NI_MAXSERV, 0) == 0)
    {
        std::cout << host << " connetced on port " << service << std::endl;
    }
    else
    {
        inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);
        std::cout << host << " connected on prot " << ntohs(client.sin_port) << std::endl;
    }

    char buff[2048];
    std::string raw_message;
    raw_message.reserve(4096);
    int err;

    while (true)
    {
        std::memset(buff, 0, 2048);
        int bytesReceived = recv(clientSocket, buff, sizeof(buff), 0);
        std::cout << "Bytes received = " << bytesReceived << std::endl;
        if (bytesReceived == SOCKET_ERROR)
        {
            err = WSAGetLastError();
            std::cerr << "Error in reciver " << err << std::endl;
            closesocket(clientSocket);
            break;
        }
        else if (bytesReceived > 0 && bytesReceived <= 2048)
        {
            raw_message.append(buff, bytesReceived);
            char welcome_msg[] = "Hello welcome to server";
            send(clientSocket, welcome_msg, sizeof(welcome_msg), 0);
        }
        else if (bytesReceived == 0)
        {
            break;
        }
    }

    std::cout << raw_message << std::endl;
    char welcome_msg[] = "Hello welcome to server";

    if (send(clientSocket, welcome_msg, sizeof(welcome_msg), 0) == SOCKET_ERROR)
    {
        err = WSAGetLastError();
        std::cerr << "Error in reciver " << err << std::endl;
        closesocket(clientSocket);
    }
    else
    {
        std::cout << "Msg sent ! " << std::endl;
    }
    closesocket(clientSocket);
}