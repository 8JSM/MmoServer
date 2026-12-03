#include "pch.h"
#include "ClientPacketHandler.h"

PacketHandlerFunc GPacketHandler[UINT16_MAX];

bool Handle_INVALID(PacketSessionRef& session, BYTE* buffer, int32 len)
{
	PacketHeader* header = reinterpret_cast<PacketHeader*>(buffer);

	std::cout << "[Error] Invalid Packet ID: " << header->id << std::endl;
	return false;
}

bool Handle_C_LOGIN(PacketSessionRef& session, Protocol::C_LOGIN& pkt)
{
	std::cout << "[Login Request] Player Name: " << pkt.name() << std::endl;
	Protocol::S_LOGIN responsePkt;

	responsePkt.set_success(true);
	responsePkt.set_playerid(100);

	SendBufferRef sendBuffer = ClientPacketHandler::MakeSendBuffer(responsePkt, Protocol::PKT_S_LOGIN);
	session->Send(sendBuffer);
	return true;
}

bool Handle_C_MOVE(PacketSessionRef& session, Protocol::C_MOVE& pkt)
{
	std::cout << "[Move Request] X:" << pkt.x()
		<< " Y:" << pkt.y()
		<< " Z:" << pkt.z()
		<< " Yaw:" << pkt.yaw() << std::endl;
	return true;
}