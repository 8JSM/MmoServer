#include "pch.h"
#include "GameSession.h"
#include "ClientPacketHandler.h"
#include "Protocol.pb.h"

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
	PacketSessionRef session = GetPacketSessionRef();
	ClientPacketHandler::HandlePacket(session, buffer, len);
	
}

void GameSession::OnSend(int32 len)
{

}