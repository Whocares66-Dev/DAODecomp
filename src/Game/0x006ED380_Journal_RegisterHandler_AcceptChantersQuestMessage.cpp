#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Messages {


class Message {
public:
    static int s_classInfo[2];
};
class GameMessage {
public:
    static int s_classInfo[2];
    struct GetType {
        static unsigned int s_guard;
    };
};
}

class Journal : public Messages::MessageReceiver, public Messages::Observer {
public:
    static void* StaticClassInfo();
    bool HandleMessage_AcceptChantersQuestMessage(void* message);
    void RegisterHandler_AcceptChantersQuestMessage();
    char pad0[0x1ec];
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler();
    bool (Journal::*fn)(void*);
};
}
}

class AcceptChantersQuestMessage {
public:
    static int s_classInfo[2];
    struct GetType {
        static unsigned int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* classInfo, void* messageClassInfo, void* handler);
};

// FUNCTION: 0x006ED380
void Journal::RegisterHandler_AcceptChantersQuestMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        h->fn = &Journal::HandleMessage_AcceptChantersQuestMessage;
    } else {
        h = 0;
    }
    if ((AcceptChantersQuestMessage::GetType::s_guard & 1) == 0) {
        AcceptChantersQuestMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo[1] = (int)Messages::Message::s_classInfo;
        }
        AcceptChantersQuestMessage::s_classInfo[1] = (int)Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(Journal::StaticClassInfo(), AcceptChantersQuestMessage::s_classInfo, h);
}
