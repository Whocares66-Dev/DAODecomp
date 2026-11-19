namespace Messages {
struct ClassNode {
    int unk0;
    void* parent;
};

class Message {
public:
    static ClassNode s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle(void* msg);
};

template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (C::*f)(const M&)) : fn(f) {}
    bool (C::*fn)(const M&);
};
}
}

class SelectedGUICharacterChangedMessage {
public:
    struct GetType {
        static unsigned s_guard;
    };
    static Messages::ClassNode s_classInfo;
};

class MessageRegistry {
public:
    void Register(void* owner, void* msgClass, void* handler);
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class MultiBaseStandIn {
};

class GUIInventory : public GUIScene, public MultiBaseStandIn {
public:
    bool HandleMessage_SelectedGUICharacterChangedMessage(const SelectedGUICharacterChangedMessage& msg);
    void RegisterHandler_SelectedGUICharacterChangedMessage();
    static Messages::ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00731F30
void GUI::GUIInventory::RegisterHandler_SelectedGUICharacterChangedMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUIInventory, SelectedGUICharacterChangedMessage,
        &GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUIInventory, SelectedGUICharacterChangedMessage,
        &GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage>(&GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage);
    if ((SelectedGUICharacterChangedMessage::GetType::s_guard & 1) == 0) {
        SelectedGUICharacterChangedMessage::GetType::s_guard |= 1;
        SelectedGUICharacterChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUIInventory::GetClassInfo::s_guard & 1) == 0) {
        GUIInventory::GetClassInfo::s_guard |= 1;
        GUIInventory::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register(&s_classInfo, &SelectedGUICharacterChangedMessage::s_classInfo, h);
}
