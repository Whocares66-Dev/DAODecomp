// Candidate for 0x0070DE20 GameModeExplore::RegisterHandler_PreMoveCharacterToLocationMessage.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
class MessageRegistry {
public:
    void Register(int* classInfo, int* messageClassInfo, void* handler);
};

void* operator_new(unsigned int size);

class GameMode {
public:
    static int* StaticClassInfo();
};

namespace Messages {


}

// keeps its own GameModeExplore: C3083 'GetClassInfo': the symbol to the left of a '::' must be a type
class GameModeExplore : public Messages::MessageReceiver, public Messages::Observer {
public:
    bool HandleMessage_PreMoveCharacterToLocationMessage(void* message);
    static int s_classInfo[2];
    class GetClassInfo {
    public:
        static unsigned int s_guard;
    };
    void RegisterHandler_PreMoveCharacterToLocationMessage();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler();
    bool (GameModeExplore::*fn)(void*);
};
}
class Message {
public:
    static int s_classInfo[2];
};
class GameMessage {
public:
    static int s_classInfo[2];
    class GetType {
    public:
        static unsigned int s_guard;
    };
};
}

class PreMoveCharacterToLocationMessage {
public:
    static int s_classInfo[2];
    class GetType {
    public:
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x0070DE20
void GameModeExplore::RegisterHandler_PreMoveCharacterToLocationMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        Messages::Private::MemberFunctionMessageHandler* p = (Messages::Private::MemberFunctionMessageHandler*)mem;
        p->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        p->fn = &GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage;
        h = p;
    } else {
        h = 0;
    }
    if ((PreMoveCharacterToLocationMessage::GetType::s_guard & 1) == 0) {
        PreMoveCharacterToLocationMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo[1] = (int)Messages::Message::s_classInfo;
        }
        PreMoveCharacterToLocationMessage::s_classInfo[1] = (int)Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo[1] = (int)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(GameModeExplore::s_classInfo, PreMoveCharacterToLocationMessage::s_classInfo, h);
}
