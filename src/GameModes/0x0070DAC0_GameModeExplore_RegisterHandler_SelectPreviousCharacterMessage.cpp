#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
class GameModeExplore;

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class Message {
public:
    static int s_classInfo;
};



class GameMessage {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class SelectPreviousCharacterMessage {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class GameMode {
public:
    static void* StaticClassInfo();
};

// two bases: member pointers are 8 bytes (fn, adjustment)
// keeps its own GameModeExplore: C2146 syntax error : missing ';' before identifier 's_classInfo'
class GameModeExplore : public GameMode, public Messages::Observer {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    bool ForwardMessageToParty(void* message);
    void RegisterHandler_SelectPreviousCharacterMessage();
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

// FUNCTION: 0x0070DAC0
void GameModeExplore::RegisterHandler_SelectPreviousCharacterMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&GameModeExplore::ForwardMessageToParty);
    } else {
        h = 0;
    }
    if (!(SelectPreviousCharacterMessage::GetType::s_guard & 1)) {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GameModeExplore::GetClassInfo::s_guard & 1)) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &SelectPreviousCharacterMessage::s_classInfo, h);
}
