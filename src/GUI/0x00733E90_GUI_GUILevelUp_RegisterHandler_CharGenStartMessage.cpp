#pragma pointers_to_members(full_generality, multiple_inheritance)

namespace GUI {

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};

class ExtraBase {
public:
    int unk0;
};

class GUILevelUp : public GUICharGenBase, public ExtraBase {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    void RegisterClass();
    void RegisterMessageHandlers();
    bool HandleMessage_CharGenStartMessage(int* msg);
    void RegisterHandler_CharGenStartMessage();
};

}

namespace Messages {

class Message {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};

class GameMessage : public Message {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace Private {
template<class C, class M, bool (C::*F)(M*)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (C::*fn)(M*);
};
}

}

class CharGenStartMessage : public Messages::GameMessage {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

void* __cdecl operator_new(unsigned int size);

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

GUI::GUICharGenBase::ClassNode GUI::GUICharGenBase::s_classInfo;
unsigned GUI::GUICharGenBase::GetClassInfo::s_guard;
GUI::GUILevelUp::ClassNode GUI::GUILevelUp::s_classInfo;
unsigned GUI::GUILevelUp::GetClassInfo::s_guard;
unsigned Messages::GameMessage::GetType::s_guard;
unsigned CharGenStartMessage::GetType::s_guard;

// FUNCTION: 0x00733E90
void GUI::GUILevelUp::RegisterHandler_CharGenStartMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUILevelUp, int, &GUILevelUp::HandleMessage_CharGenStartMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = (Handler*)mem;
        h->Messages::Private::MemberFunctionMessageHandler<GUILevelUp, int, &GUILevelUp::HandleMessage_CharGenStartMessage>::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if ((CharGenStartMessage::GetType::s_guard & 1) == 0) {
        CharGenStartMessage::GetType::s_guard = CharGenStartMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenStartMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUILevelUp::GetClassInfo::s_guard & 1) == 0) {
        GUILevelUp::GetClassInfo::s_guard = GUILevelUp::GetClassInfo::s_guard | 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard = GUICharGenBase::GetClassInfo::s_guard | 1;
            GUICharGenBase::s_classInfo.parent = GUIScene::GetClassInfo();
        }
        GUILevelUp::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUILevelUp::s_classInfo, &CharGenStartMessage::s_classInfo, h);
}
