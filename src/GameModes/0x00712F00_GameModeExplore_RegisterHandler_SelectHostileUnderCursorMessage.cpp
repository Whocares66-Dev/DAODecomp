// The legacy registry also declares a class named Messages; isolate that facade.
namespace RegistryABI {
#include "MessageRegistry.h"
}
#include "SelectHostileUnderCursorMessage.h"
// The specialization catalog's receiver stubs are not the full mode declarations.
#define GameModeExplore CatalogGameModeExplore
#define GameMode CatalogGameMode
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
    void RegisterHandler_SelectHostileUnderCursorMessage();
    bool HandleMessage(const SelectHostileUnderCursorMessage& message);
    bool HandleMessage_SelectHostileUnderCursorMessage(void* message);
};
__forceinline void* operator new(unsigned int, void* p) { return p; }
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectHostileUnderCursorMessage, &GameModeExplore::HandleMessage> SelectHostileHandler;
struct HandlerTarget { void* fn; int adjust; };

// FUNCTION: 0x00712F00
void GameModeExplore::RegisterHandler_SelectHostileUnderCursorMessage()
{
    Messages::Private::MessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*fn)(void*) = &GameModeExplore::HandleMessage_SelectHostileUnderCursorMessage;
        h = (Messages::Private::MessageHandler*)mem;
        HandlerTarget target;
        target.fn = *(void**)&fn;
        target.adjust = 0;
        Messages::Private::MessageHandler* p = new (mem) SelectHostileHandler;
        *(HandlerTarget*)&p->handlerFn = target;
        h = p;
    } else {
        h = 0;
    }
    if (!(SelectHostileUnderCursorMessage::GetType::s_guard & 1)) {
        SelectHostileUnderCursorMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectHostileUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GameModeExplore::GetClassInfo::s_guard & 1)) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((RegistryABI::MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&SelectHostileUnderCursorMessage::s_classInfo, (unsigned int)h);
}
