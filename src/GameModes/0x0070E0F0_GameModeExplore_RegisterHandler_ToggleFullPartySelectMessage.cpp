#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
struct ClassInfoT {
    int unk0;
    void* parent;
};
class Message {
public:
    static ClassInfoT s_classInfo;
};
namespace GameMessage {
    extern ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class ToggleFullPartySelectMessage {
public:
    static Messages::ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class GameMode {
public:
    static void* StaticClassInfo();
};

namespace Messages {


}

// keeps its own GameModeExplore: C3083 'GetClassInfo': the symbol to the left of a '::' must be a type
class GameModeExplore : public Messages::MessageReceiver, public Messages::Observer {
public:
    static Messages::ClassInfoT s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    bool ForwardMessageToParty(void* message);
    void RegisterHandler_ToggleFullPartySelectMessage();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GameModeExplore::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GameModeExplore::*fn)(void*);
};
}
}

// FUNCTION: 0x0070E0F0
void GameModeExplore::RegisterHandler_ToggleFullPartySelectMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&GameModeExplore::ForwardMessageToParty);
    } else {
        h = 0;
    }
    if (!(ToggleFullPartySelectMessage::GetType::s_guard & 1)) {
        ToggleFullPartySelectMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleFullPartySelectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GameModeExplore::GetClassInfo::s_guard & 1)) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &ToggleFullPartySelectMessage::s_classInfo, h);
}
