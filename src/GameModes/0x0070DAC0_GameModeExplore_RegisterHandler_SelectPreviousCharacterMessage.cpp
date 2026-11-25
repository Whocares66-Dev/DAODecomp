#include "Messages/Observer.h"
#include "SelectPreviousCharacterMessage.h"
#include "MessageRegistry.h"
// The handler header supplies overload sets but not the registration members.
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

#include "GameMode.h"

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
    void* mem = ::operator new(0x10);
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
