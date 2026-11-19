// Candidate for 0x007379C0 GUI::GUICharGen::RegisterHandler_CharGenSelectGenderMessage

class MessageRegistry {
public:
    void Register(void* a, void* b, void* h);
};

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

struct ClassNode {
    void* unk0;
    ClassNode* parent;
};

namespace Messages {
namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (C::*f)(const M&)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    virtual bool Handle(const M& m);
    bool (C::*fn)(const M&);
};
}

class Message {
public:
    static ClassNode s_classInfo;
};

class GameMessage {
public:
    struct GetType {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
};
}

class CharGenSelectGenderMessage {
public:
    struct GetType {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
};

class IPaperdollLister {
public:
    virtual void OnPaperdollChanged(float dt) = 0;
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterHandler_CharGenSelectGenderMessage();
    bool HandleMessage_CharGenSelectGenderMessage(const int& msg);
};
}

// FUNCTION: 0x007379C0
void GUI::GUICharGen::RegisterHandler_CharGenSelectGenderMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICharGen, int, &GUICharGen::HandleMessage_CharGenSelectGenderMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        new (mem) Handler(&GUICharGen::HandleMessage_CharGenSelectGenderMessage);
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(CharGenSelectGenderMessage::GetType::s_guard & 1)) {
        CharGenSelectGenderMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectGenderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GUICharGen::GetClassInfo::s_guard & 1)) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if (!(GUICharGenBase::GetClassInfo::s_guard & 1)) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (ClassNode*)GUI::GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectGenderMessage::s_classInfo, h);
}
