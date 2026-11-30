#include <iostream>
#include "Packet.h"
#include <Windows.h>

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

	while (1)
	{
		//Length Code  Data
		//[][]   [][]  [][][][]
		//
		Packet RecvData;
		//Length
		recv(ServerSocket, (char*)&RecvData.Length, 2, MSG_WAITALL);

		//Code
		recv(ServerSocket, (char*)&RecvData.Code, 2, MSG_WAITALL);

		if (RecvData.Code == MOVE)
		{
			//Data
			recv(ServerSocket, (char*)&RecvData.Data, ntohs(RecvData.Length), MSG_WAITALL);

			MovePacket Data;
			memcpy(&Data, &RecvData.Data, ntohs(RecvData.Length));

			COORD Location;
			Location.X = ntohs(((MovePacket*)&RecvData.Data)->X);
			Location.Y = ntohs(((MovePacket*)&RecvData.Data)->Y);
			SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Location);

			std::cout << "P";

			//std::cout << ntohs(((MovePacket*)&RecvData.Data)->X) << std::endl;
			//std::cout << ntohs(((MovePacket*)&RecvData.Data)->Y) << std::endl;

			//std::cout << ntohs(Data.X) << std::endl;
			//std::cout << ntohs(Data.Y) << std::endl;
		}
	}


	shutdown(ServerSocket, SD_BOTH);

	closesocket(ServerSocket);

	WSACleanup();
	return 0;
}