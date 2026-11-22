// Candidate for 0x0064D0F0 GameModePregame::RegisterHandler_ShowCreditsMessage.

// The legacy registry's Messages facade is unrelated to the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// The handler header also carries minimal receiver declarations.
#define GameMode HandlerGameMode
#define GameModePregame HandlerGameModePregame
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"
#undef GameModePregame
#undef GameMode

inline Messages::Private::MessageHandler::MessageHandler() {}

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
struct ShowCreditsMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
}

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModePregame : public GameMode {
public:
    GameModePregame(const GameModePregame& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual ~GameModePregame();
    bool HandleMessage(const Messages::ShowCreditsMessage& msg);
    bool HandleMessage_ShowCreditsMessage(const Messages::ShowCreditsMessage& msg);
    void RegisterHandler_ShowCreditsMessage();
    char pad0[0x84 - 4];
    int field84;
    int field88;
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x0064D0F0
void GameModePregame::RegisterHandler_ShowCreditsMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, Messages::ShowCreditsMessage, &GameModePregame::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModePregame::*pm)(const Messages::ShowCreditsMessage&) = &GameModePregame::HandleMessage_ShowCreditsMessage;
        struct HandlerTarget { void* fn; int adj; } v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(HandlerTarget*)&p->handlerFn = v;
        h = p;
    } else {
        h = 0;
    }
    if ((Messages::ShowCreditsMessage::GetType::s_guard & 1) == 0) {
        Messages::ShowCreditsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        Messages::ShowCreditsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePregame::GetClassInfo::s_guard & 1) == 0) {
        GameModePregame::GetClassInfo::s_guard |= 1;
        GameModePregame::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModePregame::s_classInfo, (unsigned int*)&Messages::ShowCreditsMessage::s_classInfo, (unsigned int)h);
}
