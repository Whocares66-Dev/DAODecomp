// Candidate for 0x0061B830 GUI::GUIPurchaseConfirm::RegisterHandler_CancelPurchaseMessage.

struct ClassInfoNode {
    int unk0;
    void* parent;
};

class MessageRegistry {
public:
    void Register(ClassInfoNode* owner, ClassInfoNode* cls, void* handler);
};

namespace Messages {
namespace Private {
template<class C, bool (C::*F)(void*)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    MemberFunctionMessageHandler() : fn(F) {}
    bool (C::*fn)(void*);
};
}
}

class Message {
public:
    static ClassInfoNode s_classInfo;
};

class CancelPurchaseMessage {
public:
    static ClassInfoNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class MultiBase {
public:
    virtual void unkB();
};

class GUIPurchaseConfirm : public GUIScene, public MultiBase {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassInfoNode s_classInfo;
    bool HandleMessage_CancelPurchaseMessage(void* message);
    void RegisterHandler_CancelPurchaseMessage();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00724B70
void GUI::GUIPurchaseConfirm::RegisterHandler_CancelPurchaseMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPurchaseConfirm, &GUI::GUIPurchaseConfirm::HandleMessage_CancelPurchaseMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(CancelPurchaseMessage::GetType::s_guard & 1)) {
        CancelPurchaseMessage::GetType::s_guard |= 1;
        CancelPurchaseMessage::s_classInfo.parent = &Message::s_classInfo;
    }
    if (!(GUI::GUIPurchaseConfirm::GetClassInfo::s_guard & 1)) {
        GUI::GUIPurchaseConfirm::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &CancelPurchaseMessage::s_classInfo, h);
}
