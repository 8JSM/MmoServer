#pragma once
class GameSession;

class Player
{
public:
	uint64 playerId = 0;
	std::string name;
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float yaw = 0.0f;

	std::weak_ptr<GameSession> ownerSession;
};

using PlayerRef = std::shared_ptr<Player>;