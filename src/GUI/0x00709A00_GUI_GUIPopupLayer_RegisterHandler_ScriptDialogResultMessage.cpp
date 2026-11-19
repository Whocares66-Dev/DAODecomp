// Candidate for 0x0061B830 GUI::GUIPopupLayer::RegisterHandler_ScriptDialogResultMessage.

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

class ScriptDialogResultMessage {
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

class GUIPopupLayer : public GUIScene, public MultiBase {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassInfoNode s_classInfo;
    bool HandleMessage_ScriptDialogResultMessage(void* message);
    void RegisterHandler_ScriptDialogResultMessage();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00709A00
void GUI::GUIPopupLayer::RegisterHandler_ScriptDialogResultMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPopupLayer, &GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(ScriptDialogResultMessage::GetType::s_guard & 1)) {
        ScriptDialogResultMessage::GetType::s_guard |= 1;
        ScriptDialogResultMessage::s_classInfo.parent = &Message::s_classInfo;
    }
    if (!(GUI::GUIPopupLayer::GetClassInfo::s_guard & 1)) {
        GUI::GUIPopupLayer::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &ScriptDialogResultMessage::s_classInfo, h);
}
