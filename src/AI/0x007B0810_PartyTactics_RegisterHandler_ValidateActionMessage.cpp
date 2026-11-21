// Candidate for 0x007B0810 PartyTactics::RegisterHandler_ValidateActionMessage.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};


class MessageObserver : public MessageReceiver, public Observer {
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
};
}

class PartyTactics : public SmartData::SmartObject {
public:
    void RegisterHandler_ValidateActionMessage();
    bool HandleMessage_ValidateActionMessage(void* message);
    static void* StaticClassInfo();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (PartyTactics::*f)(void*)) throw() : handler(f) {}
    virtual ~MemberFunctionMessageHandler();
    bool (PartyTactics::*handler)(void*);
};
}
}

class ValidateActionMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* info, ClassInfo* classInfo, void* handler);
};

// FUNCTION: 0x007B0810
void PartyTactics::RegisterHandler_ValidateActionMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = (Messages::Private::MemberFunctionMessageHandler*)mem;
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&PartyTactics::HandleMessage_ValidateActionMessage);
    } else {
        h = 0;
    }
    if ((ValidateActionMessage::GetType::s_guard & 1) == 0) {
        ValidateActionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ValidateActionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &ValidateActionMessage::s_classInfo, h);
}
