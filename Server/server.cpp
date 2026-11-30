#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <iostream>
#include <WinSock2.h>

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

	char Buffer[1024] = { "진영이는 언제 쏘나?" };
	//네트워크 바로 나간다 X, Send Buffer로 복사함.
	int SendBytes = send(ClientSocket, Buffer, (int)(strlen(Buffer) + 1), 0);
	//if (SendBytes < strlen(Buffer))
	//{
	//}
	if (SendBytes == 0) //close
	{
		closesocket(ClientSocket);
		exit(-1);
	}
	else if (SendBytes < 0) //close, error
	{
		closesocket(ClientSocket);
		exit(-1);
	}

	char Buffer2[1024] = { 0, };
	int RecvBytes = recv(ClientSocket, Buffer2, sizeof(Buffer2), 0);

	//if (RecvBytes < strlen(Buffer))
	//{
	//}
	if (RecvBytes == 0) //close
	{
		closesocket(ClientSocket);
		exit(-1);
	}
	else if (RecvBytes < 0) //close, error
	{
		closesocket(ClientSocket);
		exit(-1);
	}

	std::cout << Buffer2 << std::endl;


	shutdown(ClientSocket, SD_BOTH);

	closesocket(ClientSocket);
	closesocket(ListenSocket);

	WSACleanup();
	return 0;
}