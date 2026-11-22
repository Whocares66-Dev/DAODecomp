// Candidate for 0x0070DE20 GameModeExplore::RegisterHandler_PreMoveCharacterToLocationMessage.
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
// This legacy registry header has a separate vector and Messages facade.
#define vector RegistryVector
#define allocator RegistryAllocator
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"
#undef Messages
#undef allocator
#undef vector
#include "PreMoveCharacterToLocationMessage.h"
// The receiver declarations in the template catalogue are not full layouts.
#define GameMode GameModeHandlerDeclarations
#define GameModeExplore GameModeExploreHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeExplore
#undef GameMode

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
class GameMode {
public:
    static int* StaticClassInfo();
};
class GameModeExplore : public Messages::MessageReceiver, public Messages::Observer {
public:
    bool HandleMessage(const PreMoveCharacterToLocationMessage& message);
    static int s_classInfo[2];
    class GetClassInfo {
    public:
        static unsigned int s_guard;
    };
    void RegisterHandler_PreMoveCharacterToLocationMessage();
};
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PreMoveCharacterToLocationMessage, &GameModeExplore::HandleMessage> PreMoveHandler;

// FUNCTION: 0x0070DE20
void GameModeExplore::RegisterHandler_PreMoveCharacterToLocationMessage()
{
    PreMoveHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        PreMoveHandler* p = (PreMoveHandler*)mem;
        p->PreMoveHandler::MemberFunctionMessageHandler();
        // The executable stores the two-word member pointer beginning at unk4.
        struct HandlerStorage { void* vtable; bool (GameModeExplore::*fn)(const PreMoveCharacterToLocationMessage&); };
        ((HandlerStorage*)p)->fn = &GameModeExplore::HandleMessage;
        h = p;
    } else {
        h = 0;
    }
    if ((PreMoveCharacterToLocationMessage::GetType::s_guard & 1) == 0) {
        PreMoveCharacterToLocationMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PreMoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo[1] = (int)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameModeExplore::s_classInfo, (unsigned int*)&PreMoveCharacterToLocationMessage::s_classInfo, (unsigned int)h);
}
