class MessageRegistry {
public:
    void Register(int* classInfo, int* messageClassInfo, void* handler);
};

void* operator_new(unsigned int size);

class PartyBaseA {
public:
    virtual ~PartyBaseA();
    int padA[3];
};

class PartyBaseB {
public:
    virtual ~PartyBaseB();
    int padB[3];
};

class CCParty : public PartyBaseA, public PartyBaseB {
public:
    void RegisterHandler_ToggleHoldPartyMessage();
    static int* StaticClassInfo();
    bool HandleMessage_ToggleHoldPartyMessage(void* message);
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler();
    bool (CCParty::*fn)(void*);
    int unk0C;
};
}
class Message {
public:
    static int s_classInfo[];
};
class GameMessage {
public:
    static int s_classInfo[];
    struct GetType {
        static unsigned int s_guard;
    };
};
}

class ToggleHoldPartyMessage {
public:
    static int s_classInfo[2];
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x00630920
void CCParty::RegisterHandler_ToggleHoldPartyMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        h->fn = &CCParty::HandleMessage_ToggleHoldPartyMessage;
    } else {
        h = 0;
    }
    if ((ToggleHoldPartyMessage::GetType::s_guard & 1) == 0) {
        ToggleHoldPartyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo[1] = (int)Messages::Message::s_classInfo;
        }
        ToggleHoldPartyMessage::s_classInfo[1] = (int)Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(CCParty::StaticClassInfo(), ToggleHoldPartyMessage::s_classInfo, h);
}
