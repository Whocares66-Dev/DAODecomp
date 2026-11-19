void* operator_new(unsigned int size);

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
    int unk4;
};

template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    bool (C::*fn)(const M&);
};
}
}

class SetItemListFilterMessage {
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
    bool HandleMessage_SetItemListFilterMessage(const SetItemListFilterMessage& msg);
    void RegisterHandler_SetItemListFilterMessage();
    static Messages::ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};
}

// FUNCTION: 0x00731FB0
void GUI::GUIInventory::RegisterHandler_SetItemListFilterMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUIInventory, SetItemListFilterMessage,
        &GUIInventory::HandleMessage_SetItemListFilterMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUIInventory, SetItemListFilterMessage,
        &GUIInventory::HandleMessage_SetItemListFilterMessage>();
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0) {
        SetItemListFilterMessage::GetType::s_guard |= 1;
        SetItemListFilterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUIInventory::GetClassInfo::s_guard & 1) == 0) {
        GUIInventory::GetClassInfo::s_guard |= 1;
        GUIInventory::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register(&s_classInfo, &SetItemListFilterMessage::s_classInfo, h);
}
