#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* ci, void* classInfo, void* handler);
};



}

class WorldMapClosedMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class WorldMap : public Messages::MessageReceiver, public Messages::Observer {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
    bool HandleMessage_WorldMapClosedMessage(int message);
    void RegisterHandler_WorldMapClosedMessage();
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle(void* message);
};

class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (WorldMap::*f)(int)) : fn(f) {}
    bool (WorldMap::*fn)(int);
};
}
}

// FUNCTION: 0x00700B10
void WorldMap::RegisterHandler_WorldMapClosedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&WorldMap::HandleMessage_WorldMapClosedMessage);
    if ((WorldMapClosedMessage::GetType::s_guard & 1) == 0) {
        WorldMapClosedMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapClosedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(StaticClassInfo(), &WorldMapClosedMessage::s_classInfo, h);
}
