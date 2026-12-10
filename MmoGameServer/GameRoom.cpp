#include "pch.h"
#include "GameRoom.h"
#include "GameSession.h"
#include "ClientPacketHandler.h"

std::shared_ptr<GameRoom> GRoom = std::make_shared<GameRoom>();

void GameRoom::Enter(PlayerRef player)
{
	WRITE_LOCK;

	{
		Protocol::S_SPAWN spawnPkt;
		Protocol::PlayerInfo* info = spawnPkt.add_players();

		info->set_playerid(player->playerId);
		info->set_name(player->name);
		info->set_x(player->x);
		info->set_y(player->y);
		info->set_z(player->z);
		info->set_yaw(player->yaw);

		SendBufferRef sendBuffer = ClientPacketHandler::MakeSendBuffer(spawnPkt, Protocol::PKT_S_SPAWN);

		Broadcast(sendBuffer, player->playerId);
	}

	_players[player->playerId] = player;

	if (auto session = player->ownerSession.lock())
	{
		Protocol::S_ENTER_GAME enterPkt;
		enterPkt.set_success(true);
		Protocol::PlayerInfo* myInfo = enterPkt.mutable_player();
		myInfo->set_playerid(player->playerId);
		myInfo->set_name(player->name);
		myInfo->set_x(player->x);
		myInfo->set_y(player->y);
		myInfo->set_z(player->z);
		myInfo->set_yaw(player->yaw);

		session->Send(ClientPacketHandler::MakeSendBuffer(enterPkt, Protocol::PKT_S_ENTER_GAME));

		Protocol::S_SPAWN spawnPkt;
		for (auto& [id, other] : _players)
		{
			if (id == player->playerId)
				continue;

			Protocol::PlayerInfo* info = spawnPkt.add_players();
			info->set_playerid(other->playerId);
			info->set_name(other->name);
			info->set_x(other->x);
			info->set_y(other->y);
			info->set_z(other->z);
			info->set_yaw(other->yaw);

		}
		if (spawnPkt.players_size() > 0)
		{
			session->Send(ClientPacketHandler::MakeSendBuffer(spawnPkt, Protocol::PKT_S_SPAWN));
		}
	}
}
void GameRoom::Leave(PlayerRef player)
{

}

void GameRoom::HandleMove(PlayerRef player, Protocol::C_MOVE& pkt)
{

}

void GameRoom::Broadcast(SendBufferRef sendBuffer, uint64 exceptPlayerId)
{

}