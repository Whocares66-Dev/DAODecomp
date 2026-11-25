#include "PerformDefaultActionOnTargetMessage.h"
#include "MessageRegistry.h"
// Receiver-only declarations in the template header are not the complete mode layouts.
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

class GameModeBaseA { public: int unk0; };
class GameModeBaseB { public: int unk0; };

typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformDefaultActionOnTargetMessage, &GameModeExplore::HandleMessage> ActionHandler;
inline Messages::Private::MessageHandler::MessageHandler() {}
__forceinline ActionHandler* InitializeActionHandler(void* mem, bool (GameModeExplore::*pm)(const PerformDefaultActionOnTargetMessage&)) {
    ActionHandler* h = new (mem) ActionHandler;
    *(bool (GameModeExplore::**)(const PerformDefaultActionOnTargetMessage&))(&h->handlerFn) = pm;
    return h;
}

// FUNCTION: 0x007135B0
void GameModeExplore::RegisterHandler_PerformDefaultActionOnTargetMessage()
{
    ActionHandler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        h = InitializeActionHandler(mem, &GameModeExplore::HandleMessage_PerformDefaultActionOnTargetMessage);
    } else {
        h = 0;
    }
    if (!(PerformDefaultActionOnTargetMessage::GetType::s_guard & 1)) {
        PerformDefaultActionOnTargetMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformDefaultActionOnTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GameModeExplore::GetClassInfo::s_guard & 1)) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&PerformDefaultActionOnTargetMessage::s_classInfo, (unsigned int)h);
}
