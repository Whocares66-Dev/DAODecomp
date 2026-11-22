#include "PerformDefaultActionOnTargetMessage.h"
// The registry header has a legacy global Messages facade.
#define Messages LegacyMessages
#include "MessageRegistry.h"
#undef Messages
// Receiver-only declarations in the template header are not the complete mode layouts.
#define GameModeExplore HandlerGameModeExplore
#define GameMode HandlerGameMode
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameMode
#undef GameModeExplore

class GameModeBaseA { public: int unk0; };
class GameModeBaseB { public: int unk0; };
void* operator_new(unsigned int size);
class GameMode { public: static int* StaticClassInfo(); };
class GameModeExplore : public GameModeBaseA, public GameModeBaseB {
public:
    struct ClassInfoT { int unk0; int* parent; };
    static ClassInfoT s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
    void RegisterHandler_PerformDefaultActionOnTargetMessage();
    bool HandleMessage(const PerformDefaultActionOnTargetMessage& message);
    bool HandleMessage_PerformDefaultActionOnTargetMessage(const PerformDefaultActionOnTargetMessage& message);
};
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformDefaultActionOnTargetMessage, &GameModeExplore::HandleMessage> ActionHandler;
__forceinline void* operator new(unsigned int, void* p) { return p; }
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
    void* mem = operator_new(0x10);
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
