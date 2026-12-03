#pragma once
#include "Player.h"
#include "Protocol.pb.h"

class GameRoom
{
public:
	void Enter(PlayerRef player);
	void Leave(PlayerRef player);
	void HandleMove(PlayerRef player, Protocol::C_MOVE& pkt);

	void Broadcast(SendBufferRef sendBuffer, uint64 exceptPlayerId = 0);

private:
	USE_LOCK;
	std::unordered_map<uint64, PlayerRef> _players;
};

extern std::shared_ptr<GameRoom> GRoom;
