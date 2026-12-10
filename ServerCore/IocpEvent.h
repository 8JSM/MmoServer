#pragma once
#include <cstddef>
#include <type_traits>

class IocpObject;
class SendBuffer;
class Session;

enum class EventType : uint8
{
	Connect,
	Disconnect,
	Accept,
	Recv,
	Send
};
struct IocpEvent
{	// 가상 함수 추가 금지
	WSAOVERLAPPED overlapped = {};
	EventType eventType; // 어떤 종류의 작업인지 구분하기 위해 필요
	std::shared_ptr<IocpObject> owner = nullptr;

	IocpEvent(EventType type) : eventType(type)
	{
		InitBase();
	}

	void InitBase()
	{
		::memset(&overlapped, 0, sizeof(overlapped));
		owner = nullptr;
	}
};

struct AcceptEvent : public IocpEvent
{
	AcceptEvent() : IocpEvent(EventType::Accept) {}

	std::shared_ptr<Session> session = nullptr;

	void Init()
	{
		IocpEvent::InitBase();
		session = nullptr;
	}
};

struct SendEvent : public IocpEvent
{
	SendEvent() : IocpEvent(EventType::Send) {}

	std::vector<std::shared_ptr<SendBuffer>> sendBuffers;

	void Init()
	{
		IocpEvent::InitBase();
		sendBuffers.clear();
	}
};

struct RecvEvent : public IocpEvent
{
	RecvEvent() : IocpEvent(EventType::Recv) {}
};

struct ConnectEvent : public IocpEvent
{
	ConnectEvent() : IocpEvent(EventType::Connect) {}
};

struct DisconnectEvent : public IocpEvent
{
	DisconnectEvent() : IocpEvent(EventType::Disconnect) {}
};

// 컴파일 방어 코드
static_assert(std::is_standard_layout_v<IocpEvent>,
	"IocpEvent must be a standard-layout type.");
static_assert(offsetof(IocpEvent, overlapped) == 0,
	"overlapped must be the first member of IocpEvent.");

static_assert(!std::is_polymorphic_v<IocpEvent>,
	"IocpEvent must not have virtual functions.");
static_assert(!std::is_polymorphic_v<AcceptEvent>,
	"AcceptEvent must not have virtual functions.");
static_assert(!std::is_polymorphic_v<SendEvent>,
	"SendEvent must not have virtual functions.");
static_assert(!std::is_polymorphic_v<RecvEvent>,
	"RecvEvent must not have virtual functions.");
static_assert(!std::is_polymorphic_v<ConnectEvent>,
	"ConnectEvent must not have virtual functions.");
static_assert(!std::is_polymorphic_v<DisconnectEvent>,
	"DisconnectEvent must not have virtual functions.");