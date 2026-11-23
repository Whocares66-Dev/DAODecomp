#include "Messages/Observer.h"
#include "SelectPreviousCharacterMessage.h"
// Isolate the registry's legacy names from the observer vector and message namespace.
#define Messages RegistryMessages
#define vector RegistryVector
#define std RegistryContainers
#include "MessageRegistry.h"
#undef std
#undef vector
#undef Messages
// The handler header supplies overload sets but not the registration members.
#define GameMode GameModeOverloads
#define GameModeExplore GameModeExploreOverloads
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeExplore
#undef GameMode

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

class GameMode : public GameModeOverloads {
public:
    static Messages::ClassInfo* StaticClassInfo();
};
class GameModeExplore : public GameMode, public Messages::Observer {
public:
    bool HandleMessage(const SelectPreviousCharacterMessage&);
    bool ForwardMessageToParty(const SelectPreviousCharacterMessage&);
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
    void RegisterHandler_SelectPreviousCharacterMessage();
};

typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore,
    SelectPreviousCharacterMessage, &GameModeExplore::HandleMessage> PreviousHandler;

template<> inline PreviousHandler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousCharacterMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GameModeExplore::ForwardMessageToParty;
}

// FUNCTION: 0x0070DAC0
void GameModeExplore::RegisterHandler_SelectPreviousCharacterMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore,
        SelectPreviousCharacterMessage, &GameModeExplore::HandleMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if (!(SelectPreviousCharacterMessage::GetType::s_guard & 1)) {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GetClassInfo::s_guard & 1)) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo,
        (unsigned int*)&SelectPreviousCharacterMessage::s_classInfo, (unsigned int)h);
}
