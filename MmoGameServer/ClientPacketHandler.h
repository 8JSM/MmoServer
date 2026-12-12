#pragma once
#include "Protocol.pb.h"
using PacketSessionRef = std::shared_ptr<PacketSession>;
using PacketHandlerFunc = bool(*)(PacketSessionRef&, BYTE*, int32);
extern PacketHandlerFunc GPacketHandler[UINT16_MAX];

bool Handle_INVALID(PacketSessionRef& session, BYTE* buffer, int32 len);
bool Handle_C_LOGIN(PacketSessionRef& session, Protocol::C_LOGIN& pkt);
bool Handle_C_MOVE(PacketSessionRef& session, Protocol::C_MOVE& pkt);
bool Handle_C_ENTER_GAME(PacketSessionRef& session, Protocol::C_ENTER_GAME& pkt);

class ClientPacketHandler
{
public:
	static void Init()
	{
		for (int32 i = 0; i < UINT16_MAX; i++)
			GPacketHandler[i] = Handle_INVALID;

		GPacketHandler[Protocol::PKT_C_LOGIN] = [](PacketSessionRef& session, BYTE* buffer, int32 len)
			{
				return HandlePacket<Protocol::C_LOGIN>(Handle_C_LOGIN, session, buffer, len);
			};
		GPacketHandler[Protocol::PKT_C_MOVE] = [](PacketSessionRef& session, BYTE* buffer, int32 len)
			{
				return HandlePacket<Protocol::C_MOVE>(Handle_C_MOVE, session, buffer, len);
			};
		GPacketHandler[Protocol::PKT_C_ENTER_GAME] = [](PacketSessionRef& session, BYTE* buffer, int32 len)
			{
				return HandlePacket<Protocol::C_ENTER_GAME>(Handle_C_ENTER_GAME, session, buffer, len);
			};
	}
	static bool HandlePacket(PacketSessionRef& session, BYTE* buffer, int32 len)
	{
		PacketHeader* header = reinterpret_cast<PacketHeader*>(buffer);
		return GPacketHandler[header->id](session, buffer, len);
	}

	template<typename T>
	static SendBufferRef MakeSendBuffer(T& pkt, uint16 pktId)
	{
		uint16 dataSize = static_cast<uint16>(pkt.ByteSizeLong());
		uint16 packetSize = dataSize + sizeof(PacketHeader);

		SendBufferRef sendBuffer = SendBufferManager::Open(packetSize);
		PacketHeader* header = reinterpret_cast<PacketHeader*>(sendBuffer->Buffer());
		header->size = packetSize;
		header->id = pktId;

		ASSERT_CRASH(pkt.SerializeToArray(&header[1], dataSize));
		sendBuffer->Close(packetSize);
		return sendBuffer;
	}

private:

	template<typename PacketType, typename ProcessFunc>
	static bool HandlePacket(ProcessFunc func, PacketSessionRef& session, BYTE* buffer, int32 len)
	{
		PacketType pkt;
		BYTE* payload = buffer + sizeof(PacketHeader);
		int32 payloadSize = len - sizeof(PacketHeader);

		if (pkt.ParseFromArray(payload, payloadSize) == false)
			return false;

		return func(session, pkt);
	}
};

