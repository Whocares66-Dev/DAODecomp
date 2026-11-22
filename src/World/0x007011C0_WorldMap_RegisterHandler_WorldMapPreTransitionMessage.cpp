#include "WorldMapPreTransitionMessage.h"
#include "Messages/Private/MessageHandler.h"
// The template header declares only WorldMap's receiver overloads.
#define WorldMap WorldMapReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef WorldMap

namespace Messages {
class MessageRegistry {
public:
    void Register(void* ci, void* classInfo, void* handler);
};
}

class MessageReceiverBase {
public:
    virtual ~MessageReceiverBase() {}
};

class ObserverBase {
public:
    virtual ~ObserverBase() {}
};

class WorldMap : public MessageReceiverBase, public ObserverBase {
public:
    static void* StaticClassInfo();
    bool HandleMessage_WorldMapPreTransitionMessage(const WorldMapPreTransitionMessage& message);
    void RegisterHandler_WorldMapPreTransitionMessage();
};

typedef Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapPreTransitionMessage,
    &WorldMap::HandleMessage_WorldMapPreTransitionMessage> PreTransitionHandler;

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages { namespace Private {
template<> inline
MemberFunctionMessageHandler<WorldMap, WorldMapPreTransitionMessage, &WorldMap::HandleMessage_WorldMapPreTransitionMessage>::MemberFunctionMessageHandler()
{
    typedef bool (WorldMap::*Callback)(const WorldMapPreTransitionMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &WorldMap::HandleMessage_WorldMapPreTransitionMessage;
}
}}

// FUNCTION: 0x007011C0
void WorldMap::RegisterHandler_WorldMapPreTransitionMessage()
{
    PreTransitionHandler* h = new PreTransitionHandler();
    if ((WorldMapPreTransitionMessage::GetType::s_guard & 1) == 0) {
        WorldMapPreTransitionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapPreTransitionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(StaticClassInfo(), &WorldMapPreTransitionMessage::s_classInfo, h);
}
