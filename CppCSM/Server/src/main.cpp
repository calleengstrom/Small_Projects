#include <iostream>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

int main(void)
{
    // init win ock
    WSADATA wsaData;
    int wsok = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (wsok != 0)
    {
        std::cerr << "[error] WSAStartup failed\n";
        WSACleanup;
    }

    // Create a socket
    SOCKET listeningSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listeningSocket == INVALID_SOCKET)
    {
        std::cerr << "Cant create socket !\n";
        closesocket(listeningSocket);
        WSACleanup;
    }

    // Bind the ip adress and port to a socket
    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(33447);
    InetPtonA(AF_INET, "172.21.33.126", &server.sin_addr.S_un.S_addr);
    bind(listeningSocket, (sockaddr *)&server, sizeof(server));

    listen(listeningSocket, SOMAXCONN);

    sockaddr_in client;
    int clientSize = sizeof(client);

    SOCKET clientSocket = accept(listeningSocket, (sockaddr *)&client, &clientSize);
    if (clientSocket == INVALID_SOCKET)
    {
        std::cerr << "Client socked failed!\n";
        closesocket(clientSocket);
        closesocket(listeningSocket);
        WSACleanup;
    }

    char host[NI_MAXHOST];    // Client's name / ip
    char service[NI_MAXHOST]; // Clinets port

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
    std::string raw_message = "";

    while (true)
    {
        ZeroMemory(buff, 2048);

        int bytesRecived = recv(clientSocket, buff, sizeof(buff) - 1, 0);
        if (bytesRecived > 0)
        {
            raw_message.append(buff, bytesRecived);
        }
        else if (bytesRecived == 0)
        {
            break;
        }
        else
        {
            std::cerr << "Error in reciver " << WSAGetLastError << std::endl;
            break;
        }
    }
    char welcome_msg[] = "Hello welcome to server";
    send(clientSocket, welcome_msg, sizeof(welcome_msg)+1,0);

    closesocket(clientSocket);
    closesocket(listeningSocket);
    WSACleanup;
    return 1;
}