#include "ToggleRunWalkMessage.h"
#include "MessageRegistry.h"
// This translation unit retains the registration receiver's multiple-base layout.
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

class GameModeBaseA { public: int unk0; };
class GameModeBaseB { public: int unk0; };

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
    void* mem = ::operator new(0x10);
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
