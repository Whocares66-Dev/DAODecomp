namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~Observer();
};
class Message {
public:
    static struct ClassNode s_classInfo;
};
}

struct ClassNode {
    int unk0;
    void* parent;
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIItemExamine : public GUIScene, public Messages::Observer {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_ShowItemExamineMessage(int param_1);
    void RegisterHandler_ShowItemExamineMessage();
};
}

class ShowItemExamineMessage {
public:
    static ClassNode s_classInfo;
    class GetType {
    public:
        static unsigned s_guard;
    };
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIItemExamine::*f)(int)) : fn(f) {}
    bool (GUI::GUIItemExamine::*fn)(int);
};
}
}

class MessageRegistry {
public:
    void Register(ClassNode* cls, ClassNode* msgCls, Messages::Private::MemberFunctionMessageHandler* h);
};

// FUNCTION: 0x00720230
void GUI::GUIItemExamine::RegisterHandler_ShowItemExamineMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::GUIItemExamine::HandleMessage_ShowItemExamineMessage);
    if ((ShowItemExamineMessage::GetType::s_guard & 1) == 0) {
        ShowItemExamineMessage::GetType::s_guard = ShowItemExamineMessage::GetType::s_guard | 1;
        ShowItemExamineMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(&s_classInfo, &ShowItemExamineMessage::s_classInfo, h);
}
