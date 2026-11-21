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

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle(void* message);
};

template<class T, class M>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (T::*f)(int)) : fn(f) {}
    bool (T::*fn)(int);
};
}
}

class WorldMapSwapMapsMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Messages {


}

class WorldMap : public Messages::MessageReceiver, public Messages::Observer {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
    bool HandleMessage_WorldMapSwapMapsMessage(int message);
    void RegisterHandler_WorldMapSwapMapsMessage();
};

// FUNCTION: 0x007014A0
void WorldMap::RegisterHandler_WorldMapSwapMapsMessage()
{
    Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapSwapMapsMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapSwapMapsMessage>(&WorldMap::HandleMessage_WorldMapSwapMapsMessage);
    if ((WorldMapSwapMapsMessage::GetType::s_guard & 1) == 0) {
        WorldMapSwapMapsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapSwapMapsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(StaticClassInfo(), &WorldMapSwapMapsMessage::s_classInfo, h);
}
