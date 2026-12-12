#include "pch.h"
#include "ClientPacketHandler.h"
#include "GameSession.h"
#include "GameRoom.h"

PacketHandlerFunc GPacketHandler[UINT16_MAX];

static std::atomic<uint64> GPlayerIdGenerator = 1;

bool Handle_INVALID(PacketSessionRef& session, BYTE* buffer, int32 len)
{
	PacketHeader* header = reinterpret_cast<PacketHeader*>(buffer);

	std::cout << "[Error] Invalid Packet ID: " << header->id << std::endl;
	return false;
}

bool Handle_C_LOGIN(PacketSessionRef& session, Protocol::C_LOGIN& pkt)
{
	uint64 newId = GPlayerIdGenerator.fetch_add(1);
	std::cout << "[Login Request] Player Name: " << pkt.name() << std::endl;
	Protocol::S_LOGIN responsePkt;

	responsePkt.set_success(true);
	responsePkt.set_playerid(newId);

	SendBufferRef sendBuffer = ClientPacketHandler::MakeSendBuffer(responsePkt, Protocol::PKT_S_LOGIN);
	session->Send(sendBuffer);
	return true;
}

bool Handle_C_MOVE(PacketSessionRef& session, Protocol::C_MOVE& pkt)
{
	auto gameSession = std::static_pointer_cast<GameSession>(session);

	if (gameSession->_currentPlayer == nullptr)
		return false;

	GRoom->HandleMove(gameSession->_currentPlayer, pkt);
	std::cout << "[Move Request] X:" << pkt.x()
		<< " Y:" << pkt.y()
		<< " Z:" << pkt.z()
		<< " Yaw:" << pkt.yaw() << std::endl;
	return true;
}

bool Handle_C_ENTER_GAME(PacketSessionRef& session, Protocol::C_ENTER_GAME& pkt)
{
	auto gameSession = std::static_pointer_cast<GameSession>(session);

	PlayerRef player = std::make_shared<Player>();

	player->playerId = pkt.playerid();
	player->name = "Player_" + std::to_string(pkt.playerid());
	player->ownerSession = gameSession;

	gameSession->_currentPlayer = player;

	GRoom->Enter(player);
	return true;

}