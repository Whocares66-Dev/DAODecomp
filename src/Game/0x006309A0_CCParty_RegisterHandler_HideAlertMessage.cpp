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
    void RegisterHandler_HideAlertMessage();
    static int* StaticClassInfo();
    bool HandleMessage_HideAlertMessage(void* message);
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
}

class HideAlertMessage {
public:
    static int s_classInfo[2];
};

namespace GetType {
extern unsigned int s_guard;
}

// FUNCTION: 0x006309A0
void CCParty::RegisterHandler_HideAlertMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        h->fn = &CCParty::HandleMessage_HideAlertMessage;
    } else {
        h = 0;
    }
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard |= 1;
        HideAlertMessage::s_classInfo[1] = (int)Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(CCParty::StaticClassInfo(), HideAlertMessage::s_classInfo, h);
}
