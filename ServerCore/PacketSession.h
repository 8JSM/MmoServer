#pragma once
#include "Session.h"
class PacketSession : public Session
{

public:
	PacketSession() = default;
	virtual ~PacketSession() = default;

	std::shared_ptr<PacketSession> GetPacketSessionRef()
	{
		return std::static_pointer_cast<PacketSession>(shared_from_this());
	}

protected:
	virtual int32 OnRecv(BYTE* buffer, int32 len) sealed override;

	virtual void OnRecvPacket(BYTE* buffer, int32 len) = 0;
};

