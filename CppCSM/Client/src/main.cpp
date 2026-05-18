#include <iostream>
#include <ws2tcpip.h>
#include <bits/stdc++.h>

int main(void)
{
    const std::string host_ip = "192.168.0.192";
    const int host_port = 44332;
    WSADATA wsa_data;
    int wsok = WSAStartup(MAKEWORD(2, 2), &wsa_data);
    if (wsok != 0)
    {
        std::cerr << "[error] WSAStartup failed " << WSAGetLastError() << "\n";
        return 0;
    }
    else
    {
        std::cout << "The winsock started" << std::endl;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET)
    {
        std::cerr << "[error] socket failed " << WSAGetLastError() << "\n";
        return 0;
        WSACleanup();
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(44332);
    InetPtonA(AF_INET, "192.168.0.192", &server.sin_addr.S_un.S_addr);
    if (connect(sock, (SOCKADDR *)&server, sizeof(server)) == SOCKET_ERROR)
    {
        std::cerr << "Client connect failed" << WSAGetLastError() << "\n";
        WSACleanup();
    }
    else
    {
        std::cout << "Connect OK" << std::endl;
    }
    char join_msg[] = "Hello there !";

    if (send(sock, join_msg, sizeof(join_msg), 0) == SOCKET_ERROR)
    {
        std::cerr << "Failed to send msg " << WSAGetLastError();
        WSACleanup();
    }
    else
    {
        std::cout << "Msg sent ! " << std::endl;
    }

    char buff[2048];
    int bytesReceived = recv(sock, buff, sizeof(buff), 0);

    if (bytesReceived > 0)
    {
        std::string msg(buff, bytesReceived);
        std::cout << "Message received : " << msg << std::endl;
    }

    closesocket(sock);
    WSACleanup();
}