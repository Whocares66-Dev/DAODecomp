struct ClassNode {
    int unk0;
    ClassNode* parent;
};

class AutoLevelUpMessage;
class GUICharGenBase;

namespace Messages {
class MessageReceiver {
public:
    static ClassNode s_classInfo;
};

class Message {
public:
    static ClassNode s_classInfo;
};

class GameMessage : public Message {
public:
    static ClassNode s_classInfo;
    struct GetType { static unsigned s_guard; };
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
template<class T, class M, bool (T::*F)(int*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    virtual void Handle(void* msg);
    int unk4;
    bool (T::*fn_)(int*);
    MemberFunctionMessageHandler() : fn_(F) {}
};
}
}

class AutoLevelUpMessage : public Messages::GameMessage {
public:
    static ClassNode s_classInfo;
    struct GetType { static unsigned s_guard; };
};

class MessageRegistry {
public:
    void Register(ClassNode* owner, ClassNode* msgType, void* handler);
};

void* __cdecl operator_new(unsigned int size);

namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Message {
public:
    void* RegisterClass();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUI::GUIScene {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
    bool HandleMessage_AutoLevelUpMessage(int* message);
    void RegisterHandler_AutoLevelUpMessage();
};
}

// FUNCTION: 0x007FD250
void GUI::GUICharGenBase::RegisterHandler_AutoLevelUpMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUICharGenBase, AutoLevelUpMessage, &GUICharGenBase::HandleMessage_AutoLevelUpMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUICharGenBase, AutoLevelUpMessage, &GUICharGenBase::HandleMessage_AutoLevelUpMessage>();
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0) {
        AutoLevelUpMessage::GetType::s_guard = AutoLevelUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AutoLevelUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
        GUICharGenBase::GetClassInfo::s_guard = GUICharGenBase::GetClassInfo::s_guard | 1;
        GUICharGenBase::s_classInfo.parent = (ClassNode*)GUIScene::GetClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(&GUICharGenBase::s_classInfo, &AutoLevelUpMessage::s_classInfo, h);
}
