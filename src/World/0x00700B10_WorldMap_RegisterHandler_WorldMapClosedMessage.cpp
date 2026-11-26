#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "WorldMap.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "WorldMapClosedMessage.h"

namespace Messages {
class MessageRegistry {
public:
    void Register(void* ci, void* classInfo, void* handler);
};
}

namespace Registration {
class WorldMap : public Messages::MessageReceiver, public Messages::Observer, public ::WorldMap {
public:
    static void* StaticClassInfo();
    bool HandleMessage_WorldMapClosedMessage(const WorldMapClosedMessage& message);
    void RegisterHandler_WorldMapClosedMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<Registration::WorldMap, WorldMapClosedMessage,
    &Registration::WorldMap::HandleMessage_WorldMapClosedMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::WorldMap::*Method)(const WorldMapClosedMessage&);
    Method method = &Registration::WorldMap::HandleMessage_WorldMapClosedMessage;
    *reinterpret_cast<Method*>(&handlerFn) = method;
}
extern int DAT_00c1d264;

// FUNCTION: 0x00700B10
void Registration::WorldMap::RegisterHandler_WorldMapClosedMessage()
{
    Handler* h = new Handler();
    if ((WorldMapClosedMessage::GetType::s_guard & 1) == 0) {
        WorldMapClosedMessage::GetType::s_guard |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapClosedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(StaticClassInfo(), &WorldMapClosedMessage::s_classInfo, h);
}
