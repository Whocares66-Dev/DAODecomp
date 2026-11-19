namespace Messages {
class ClassNode {
public:
    int unk0;
    ClassNode* parent;
};

class Message {
public:
    static ClassNode s_classInfo;
};

class GameMessage : public Message {
public:
    static ClassNode s_classInfo;
    class GetType {
    public:
        static unsigned s_guard;
    };
};

namespace Private {
struct MemberPtr {
    void* fn;
    int adjustor;
};
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(MemberPtr p) : target(p) {}
    virtual ~MemberFunctionMessageHandler() {}
    int pad4;
    MemberPtr target;
};
}

class MessageRegistry {
public:
    void Register(ClassNode* a, ClassNode* b, void* handler);
};
}

class ImportHeroMessage : public Messages::GameMessage {
public:
    static Messages::ClassNode s_classInfo;
    class GetType {
    public:
        static unsigned s_guard;
    };
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    static Messages::ClassNode s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};

class GUICharGen : public GUICharGenBase {
public:
    void RegisterHandler_ImportHeroMessage();
    static void HandleMessage_ImportHeroMessage(void* msg);
    static Messages::ClassNode s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00738A20
void GUI::GUICharGen::RegisterHandler_ImportHeroMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        Messages::Private::MemberPtr p;
        p.fn = (void*)HandleMessage_ImportHeroMessage;
        p.adjustor = 0;
        h = (Messages::Private::MemberFunctionMessageHandler*)mem;
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(p);
        h = (Messages::Private::MemberFunctionMessageHandler*)mem;
    } else {
        h = 0;
    }
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0) {
        ImportHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ImportHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassNode*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(&GUICharGen::s_classInfo, &ImportHeroMessage::s_classInfo, h);
}
