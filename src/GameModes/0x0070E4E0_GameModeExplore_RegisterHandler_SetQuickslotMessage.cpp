// Candidate for 0x0070E4E0 GameModeExplore::RegisterHandler_SetQuickslotMessage.

#include "SetQuickslotMessage.h"
// Prefer the consolidated receiver declarations to the overload-only receiver views.
#define GameMode HeaderGameMode
#define GameModeExplore HeaderGameModeExplore
#include <Messages/Private/MemberFunctionMessageHandler.h>
#undef GameModeExplore
#undef GameMode
#include <Messages/Private/MessageHandler.h>
#define DAOH_GCI_GUARD_T unsigned int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>
class GameMode {
public:
    static void* StaticClassInfo();
};
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* classInfoBase, ClassInfo* classInfo, void* handler);
};
}

// FUNCTION: 0x0070E4E0
void GameModeExplore::RegisterHandler_SetQuickslotMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SetQuickslotMessage, &GameModeExplore::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    Handler* r;
    if (h != 0)
    {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SetQuickslotMessage;
        struct TargetValue { void* fn; int adjustment; } value;
        value.fn = *(void**)&pm;
        value.adjustment = 0;
        h->Handler::MemberFunctionMessageHandler();
        *(TargetValue*)&h->handlerFn = value;
        r = h;
    }
    else
    {
        r = 0;
    }
    h = r;
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0)
    {
        SetQuickslotMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetQuickslotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0)
    {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(&GameModeExplore::s_classInfo, &SetQuickslotMessage::s_classInfo, h);
}
