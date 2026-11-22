// Candidate for 0x00719760 GameModeCharGen::RegisterHandler_CharGenGoBackMessage.

// The registry header uses a legacy class name for the messaging facade.
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
// Keep the header's receiver overload catalog distinct from the local receivers.
#define GameMode HeaderGameMode
#define GameModeCharGen HeaderGameModeCharGen
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GameModeCharGen
#undef GameMode
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
struct Message {
    static ClassInfo s_classInfo;
};
struct GameMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
struct CharGenGoBackMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

}

inline Messages::Private::MessageHandler::MessageHandler() {}

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeCharGen : public GameMode {
public:
    bool HandleMessage(const Messages::CharGenGoBackMessage& msg);
    bool HandleMessage_CharGenGoBackMessage(const Messages::CharGenGoBackMessage& msg);
    void RegisterHandler_CharGenGoBackMessage();
    char pad0[0x84 - 4];
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x00719880
void GameModeCharGen::RegisterHandler_CharGenGoBackMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, Messages::CharGenGoBackMessage, &GameModeCharGen::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModeCharGen::*pm)(const Messages::CharGenGoBackMessage&) = &GameModeCharGen::HandleMessage_CharGenGoBackMessage;
        struct HandlerBinding {
            bool (Messages::Private::Target::*fn)(void*);
            int adj;
        } v;
        *(void**)&v.fn = *(void**)&pm;
        v.adj = 0;
        *(HandlerBinding*)&p->handlerFn = v;
        h = p;
    } else {
        h = 0;
    }
    if ((Messages::CharGenGoBackMessage::GetType::s_guard & 1) == 0) {
        Messages::CharGenGoBackMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        Messages::CharGenGoBackMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeCharGen::GetClassInfo::s_guard & 1) == 0) {
        GameModeCharGen::GetClassInfo::s_guard |= 1;
        GameModeCharGen::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeCharGen::s_classInfo, (unsigned int*)&Messages::CharGenGoBackMessage::s_classInfo, (unsigned int)h);
}
