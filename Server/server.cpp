#include <iostream>
#include <conio.h>
#include "Packet.h"


#pragma comment(lib, "ws2_32")



int main()
{

	WSAData wsaData;
	WSAStartup(MAKEWORD(2,2), &wsaData);

	//IPv4, TCP(Transmission Control Protocol)
	SOCKET ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	sockaddr_in ListenSockAddr;
	memset(&ListenSockAddr, 0, sizeof(ListenSockAddr));
	ListenSockAddr.sin_family = PF_INET;
	//ListenSockAddr.sin_addr.S_un.S_addr
	ListenSockAddr.sin_addr.s_addr = inet_addr("192.168.0.173");
	ListenSockAddr.sin_port = htons(23033);
	bind(ListenSocket, (sockaddr*)&ListenSockAddr, sizeof(ListenSockAddr));

	listen(ListenSocket, 5);

	sockaddr_in ClientSocketAddr;
	memset(&ClientSocketAddr, 0, sizeof(ClientSocketAddr));
	int ClientSockAddrLength = sizeof(ClientSocketAddr);
	SOCKET ClientSocket = accept(ListenSocket, (sockaddr*)&ClientSocketAddr, &ClientSockAddrLength);
	int X = 10;
	int Y = 10;
	while (1)
	{
		//serialize, flatbuffer, protobuffer
		Packet SendPacket;

		//char Buffer[1024];
		//memcpy(&Buffer[0], 4, 2);
		//memcpy(&Buffer[2], Code, 2);
		//memcpy(&Buffer[5], Data, 4);

		SendPacket.Code = MOVE;
		MovePacket Data;

		int KeyCode = _getch();

		if (KeyCode == 'w')
		{
			Y--;
		}
		if (KeyCode == 's')
		{
			Y++;
		}
		if (KeyCode == 'a')
		{
			X--;
		}
		if (KeyCode == 'd')
		{
			X++;
		}

		Data.SetPacket(X, Y);
		

		memcpy(&SendPacket.Data, &Data, sizeof(Data));
		//Length Code  Data
		//[][]   [][]  [][][][]
		//6       MOVE   X   Y
		SendPacket.SetLength(sizeof(Data));

		send(ClientSocket, (char*)&SendPacket, sizeof(Data) + 4, 0);
	}


	shutdown(ClientSocket, SD_BOTH);

	closesocket(ClientSocket);
	closesocket(ListenSocket);

	WSACleanup();
	return 0;
}