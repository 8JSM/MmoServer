#pragma once
#include "Player.h"
class GameSession :
    public PacketSession
{
public:
    GameSession() = default;
    virtual ~GameSession() = default;

public:
    PlayerRef _currentPlayer;
protected:

    virtual void OnConnected() override;
    virtual void OnDisconnected() override;
    virtual void OnRecvPacket(BYTE* buffer, int32 len) override;
    virtual void OnSend(int32 len) override;
};

