void* __cdecl operator_new(unsigned int size);

struct ClassNode {
    int unk0;
    void* parent;
};

struct PmfVal {
    void* fn;
    int adj;
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};

class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};

class MessageRegistry {
public:
    void Register(ClassNode* receiverClass, ClassNode* messageClass, void* handler);
};

namespace Private {
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() {}
    int unk4;
    void* fn;
    int extra;
};
}
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIInventory : public GUIScene {
public:
    static ClassNode s_classInfo;
    __forceinline void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    void HandleMessage_SetBackpackSortMessage(void* msg);
    void RegisterHandler_SetBackpackSortMessage();
};
}

struct SetBackpackSortMessage {
    static ClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

ClassNode Messages::Message::s_classInfo;
ClassNode SetBackpackSortMessage::s_classInfo;
ClassNode GUI::GUIInventory::s_classInfo;

// FUNCTION: 0x00732130
void GUI::GUIInventory::RegisterHandler_SetBackpackSortMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* p = operator_new(0x10);
    if (p != 0) {
        void (GUI::GUIInventory::*pmf)(void*) = &GUI::GUIInventory::HandleMessage_SetBackpackSortMessage;
        PmfVal v;
        v.fn = *(void**)&pmf;
        v.adj = 0;
        ((Messages::Private::MemberFunctionMessageHandler*)p)->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        *(PmfVal*)&((Messages::Private::MemberFunctionMessageHandler*)p)->fn = v;
        h = (Messages::Private::MemberFunctionMessageHandler*)p;
    } else {
        h = 0;
    }
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0) {
        SetBackpackSortMessage::GetType::s_guard = SetBackpackSortMessage::GetType::s_guard | 1;
        SetBackpackSortMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    ((Messages::MessageRegistry*)this)->Register(&GUI::GUIInventory::s_classInfo, &SetBackpackSortMessage::s_classInfo, h);
}
