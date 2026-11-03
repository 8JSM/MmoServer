#include "pch.h"
#include "GameSession.h"

void GameSession::OnConnected()
{
	std::cout << "[Server] Client Connected: " <<  GetSessionRef().get() << std::endl;
}

void GameSession::OnDisconnected()
{
	std::cout << "[Server] Client Disconnected: " << GetSessionRef().get() << std::endl;
}

void GameSession::OnRecvPacket(BYTE* buffer, int32 len)
{
	PacketHeader* header = reinterpret_cast<PacketHeader*>(buffer);
	std::cout << "[Server Recv] Packet ID: " << header->id << ", Size: " << header->size << std::endl;
	SendBufferRef sendBuffer = SendBufferManager::Open(len);
	::memcpy(sendBuffer->Buffer(), buffer, len);
	sendBuffer->Close(len);

	Send(sendBuffer);

	
}

void GameSession::OnSend(int32 len)
{

}