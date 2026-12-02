#include "pch.h"
#include "GameSession.h"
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
	PacketHeader* header = reinterpret_cast<PacketHeader*>(buffer);
	std::cout << "[Server Recv] Packet ID: " << header->id << ", Size: " << header->size << std::endl;

	BYTE* payload = buffer + sizeof(PacketHeader);
	int32 payloadSize = len - sizeof(PacketHeader);

	switch (header->id)
	{
	case Protocol::MsgId::PKT_C_LOGIN:
	{
		Protocol::C_LOGIN loginPkt;

		if (loginPkt.ParseFromArray(payload, payloadSize))
		{
			std::cout << "[Login Request] Player Name : " << loginPkt.name() << std::endl;

			Protocol::S_LOGIN responsePkt;

			responsePkt.set_success(true);
			responsePkt.set_playerid(100);

			uint16 dataSize = static_cast<uint16>(responsePkt.ByteSizeLong());
			uint16 packetSize = dataSize + sizeof(PacketHeader);

			SendBufferRef sendBuffer = SendBufferManager::Open(packetSize);
			PacketHeader* sendHeader = reinterpret_cast<PacketHeader*>(sendBuffer->Buffer());
			sendHeader->size = packetSize;
			sendHeader->id = Protocol::MsgId::PKT_S_LOGIN;

			responsePkt.SerializeToArray(&sendHeader[1], dataSize);
			Send(sendBuffer);

		}
		break;
	}
	case Protocol::MsgId::PKT_C_MOVE:
	{
		Protocol::C_MOVE movePkt;
		if (movePkt.ParseFromArray(payload, payloadSize)) // 2. 바이트 데이터를 객체로 역직렬화
		{
			// 3. 성공적으로 복원되었다면, 좌표 정보를 꺼내서 콘솔에 출력
			std::cout << "[Move Request] X:" << movePkt.x()
				<< " Y:" << movePkt.y()
				<< " Z:" << movePkt.z()
				<< " Yaw:" << movePkt.yaw() << std::endl;
		}
		break;
	}
	default:
		std::cout << "Unknown Packet ID: " << header->id << std::endl;
		break;
	}

	
}

void GameSession::OnSend(int32 len)
{

}