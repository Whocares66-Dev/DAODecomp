// Candidate for 0x00719760 GameModeCharGen::RegisterHandler_FindAbilityChainsMessage.

#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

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
}

struct FindAbilityChainsMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Registration {
class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeCharGen : public GameMode {
public:
    bool HandleMessage(const ::FindAbilityChainsMessage& msg);
    bool HandleMessage_FindAbilityChainsMessage(const ::FindAbilityChainsMessage& msg);
    void RegisterHandler_FindAbilityChainsMessage();
    char pad0[0x84 - 4];
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x00719760
void GameModeCharGen::RegisterHandler_FindAbilityChainsMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<::GameModeCharGen, ::FindAbilityChainsMessage, &::GameModeCharGen::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModeCharGen::*pm)(const ::FindAbilityChainsMessage&) = &GameModeCharGen::HandleMessage_FindAbilityChainsMessage;
        struct MemberPointer { void* fn; int adj; } v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<MemberPointer*>(&p->handlerFn) = v;
        h = p;
    } else {
        h = 0;
    }
    if ((::FindAbilityChainsMessage::GetType::s_guard & 1) == 0) {
        ::FindAbilityChainsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ::FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeCharGen::GetClassInfo::s_guard & 1) == 0) {
        GameModeCharGen::GetClassInfo::s_guard |= 1;
        GameModeCharGen::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeCharGen::s_classInfo, (unsigned int*)&::FindAbilityChainsMessage::s_classInfo, (unsigned int)h);
}

}
