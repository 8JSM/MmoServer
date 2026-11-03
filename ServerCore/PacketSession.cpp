#include "pch.h"
#include "PacketSession.h"

int32 PacketSession::OnRecv(BYTE* buffer, int32 len)
{
	int32 processLen = 0;
	while (true)
	{
		int32 dataSize = len - processLen;

		// 최소 헤더 크기 만큼 왔는지 확인
		if (dataSize < sizeof(PacketHeader))
			break;

		//패킷 헤더 파싱
		PacketHeader* header = reinterpret_cast<PacketHeader*>(&buffer[processLen]);

		//헤더에 적힌 패킷 크기가 비정상적으로 적다면 연결 종료
		if (header->size < sizeof(PacketHeader))
		{
			Disconnect(L"Invalid Packet Size");
			break;
		}

		//온전한 패킷 완성 전 대기
		if (dataSize < header->size)
			break;

		//온전한 패킷 완성 하위 클래스 패킷 처리
		OnRecvPacket(&buffer[processLen], header->size);

		//처리한 만큼 오프셋 이동
		processLen += header->size;

	}
	return processLen;
}