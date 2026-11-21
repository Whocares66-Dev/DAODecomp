#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "LoadPresetMessage.h"  // verified class header (tools/adopt.py)
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class PartyTactics;

namespace Messages {


}

class MessageRegistry {
public:
    void Register(void* classInfo, void* loadClassInfo, void* handler);
};

namespace Messages {


}

class PartyTactics : public Messages::MessageReceiver, public Messages::Observer {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
    bool HandleMessage_LoadPresetMessage(void* message);
    void RegisterHandler_LoadPresetMessage();
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (PartyTactics::*f)(void*)) : fn(f) {}
    virtual void Dispatch(void* message);
    bool (PartyTactics::*fn)(void*);
};
}
}



void* operator_new(unsigned int size);

// FUNCTION: 0x007AE850
void PartyTactics::RegisterHandler_LoadPresetMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&PartyTactics::HandleMessage_LoadPresetMessage);
    } else {
        h = 0;
    }
    if ((LoadPresetMessage::GetType::s_guard & 1) == 0) {
        LoadPresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadPresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &LoadPresetMessage::s_classInfo, h);
}
