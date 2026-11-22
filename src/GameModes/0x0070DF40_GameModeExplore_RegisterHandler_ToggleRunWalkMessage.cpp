#include "ToggleRunWalkMessage.h"
// The legacy registry exposes a class named Messages, not the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// This translation unit retains the registration receiver's multiple-base layout.
#define GameMode HeaderGameMode
#define GameModeExplore HeaderGameModeExplore
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeExplore
#undef GameMode

class GameModeBaseA { public: int unk0; };
class GameModeBaseB { public: int unk0; };
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }
class GameMode {
public:
    static int* StaticClassInfo();
};
class GameModeExplore : public GameModeBaseA, public GameModeBaseB {
public:
    struct ClassInfoT { int unk0; int* parent; };
    static ClassInfoT s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
    void RegisterHandler_ToggleRunWalkMessage();
    bool ForwardMessageToParty(void* message);
    bool HandleMessage(const ToggleRunWalkMessage& message);
};
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleRunWalkMessage, &GameModeExplore::HandleMessage> RunWalkHandler;
__forceinline RunWalkHandler* ConstructHandler(void* mem, bool (GameModeExplore::*fn)(void*)) {
    RunWalkHandler* h = new (mem) RunWalkHandler;
    *(bool (GameModeExplore::**)(void*))(&h->handlerFn) = fn;
    return h;
}

// FUNCTION: 0x0070DF40
void GameModeExplore::RegisterHandler_ToggleRunWalkMessage()
{
    RunWalkHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = ConstructHandler(mem, &GameModeExplore::ForwardMessageToParty);
    } else {
        h = 0;
    }
    if (!(ToggleRunWalkMessage::GetType::s_guard & 1)) {
        ToggleRunWalkMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleRunWalkMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GameModeExplore::GetClassInfo::s_guard & 1)) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&ToggleRunWalkMessage::s_classInfo, (unsigned int)h);
}
