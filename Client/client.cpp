#include <iostream>

#include "Packet.h"

#pragma comment(lib, "ws2_32")


int main()
{
	WSAData wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	//IPv4, TCP(Transmission Control Protocol)
	SOCKET ServerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	sockaddr_in ServerSockAddr;
	memset(&ServerSockAddr, 0, sizeof(ServerSockAddr));
	ServerSockAddr.sin_family = PF_INET;
	ServerSockAddr.sin_addr.s_addr = inet_addr("192.168.0.173");
	ServerSockAddr.sin_port = htons(23033);

	connect(ServerSocket, (sockaddr*)&ServerSockAddr, sizeof(ServerSockAddr));

	shutdown(ServerSocket, SD_BOTH);

	closesocket(ServerSocket);

	WSACleanup();
	return 0;
}