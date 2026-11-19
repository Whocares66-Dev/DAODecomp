class MessageRegistry {
public:
    void Register(int* classInfo, int* messageClassInfo, void* handler);
};

void* operator_new(unsigned int size);

class TutorialBaseA {
public:
    int padA[3];
};

class TutorialBaseB {
public:
    int padB[3];
};

class TutorialControl : public TutorialBaseA, public TutorialBaseB {
public:
    void RegisterHandler_ConsumeTutorialMessage();
    static int* StaticClassInfo();
    void HandleMessage_ConsumeTutorialMessage();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    __forceinline MemberFunctionMessageHandler(void (TutorialControl::*f)()) { fn = f; }
    virtual ~MemberFunctionMessageHandler();
    void (TutorialControl::*fn)();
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

class ConsumeTutorialMessage {
public:
    static int s_classInfo[2];
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x006938D0
void TutorialControl::RegisterHandler_ConsumeTutorialMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&TutorialControl::HandleMessage_ConsumeTutorialMessage);
    } else {
        h = 0;
    }
    if ((ConsumeTutorialMessage::GetType::s_guard & 1) == 0) {
        ConsumeTutorialMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo[1] = (int)Messages::Message::s_classInfo;
        }
        ConsumeTutorialMessage::s_classInfo[1] = (int)Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(TutorialControl::StaticClassInfo(), ConsumeTutorialMessage::s_classInfo, h);
}
