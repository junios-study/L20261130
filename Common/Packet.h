#pragma once

#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <WinSock2.h>


#define MOVE				1
#define SPAWN				2
#define DESTROY				3
#define RPC					100
#define REPLICATED			200

struct PacketHeader
{
	//char Length[2];
	unsigned short Length;
	unsigned short Code;
};

struct Packet : public PacketHeader
{
	char Data[65536] = { 0, };

	void SetLength(int NewLength)
	{
		Length = NewLength;
		Length = htons(Length); //byteorder º¯°æ
	}
};

//4byte = char Data[4];
struct MovePacket
{
	unsigned short X;
	unsigned short Y;

	void SetPacket(unsigned short InX, unsigned short InY)
	{
		X = InX;
		Y = InY;
		X = htons(X);
		Y = htons(Y);
	}
};