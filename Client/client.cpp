#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <iostream>
#include <WinSock2.h>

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

	char Buffer2[1024] = { 0, };
	int RecvBytes = recv(ServerSocket, Buffer2, sizeof(Buffer2), 0);

	//if (RecvBytes < strlen(Buffer))
	//{
	//}
	if (RecvBytes == 0) //close
	{
		closesocket(ServerSocket);
		exit(-1);
	}
	else if (RecvBytes < 0) //close, error
	{
		closesocket(ServerSocket);
		exit(-1);
	}

	std::cout << Buffer2 << std::endl;


	char Buffer[1024] = { "오늘 점심에 쏘는걸로." };
	//네트워크 바로 나간다 X, Send Buffer로 복사함.
	int SendBytes = send(ServerSocket, Buffer, (int)(strlen(Buffer) + 1), 0);
	//if (SendBytes < strlen(Buffer))
	//{
	//}
	if (SendBytes == 0) //close
	{
		closesocket(ServerSocket);
		exit(-1);
	}
	else if (SendBytes < 0) //close, error
	{
		closesocket(ServerSocket);
		exit(-1);
	}


	shutdown(ServerSocket, SD_BOTH);

	closesocket(ServerSocket);

	WSACleanup();
	return 0;
}