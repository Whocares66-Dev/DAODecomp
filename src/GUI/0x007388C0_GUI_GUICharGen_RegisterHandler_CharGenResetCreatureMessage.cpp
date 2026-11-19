namespace Messages {
struct Message {
    struct ClassNode { int unk0; void* parent; };
    static ClassNode s_classInfo;
};
struct GameMessage {
    struct GetType { static unsigned s_guard; };
    struct ClassNode { int unk0; void* parent; };
    static Message::ClassNode s_classInfo;
};
namespace Private {
template<class C, class M> class MemberFunctionMessageHandler {
public:
    typedef bool (C::*Fn)(const M&);
    MemberFunctionMessageHandler(Fn f) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    Fn fn;
};
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class CharGenResetCreatureMessage {
public:
    struct GetType { static unsigned s_guard; };
    struct ClassNode { int unk0; void* parent; };
    static ClassNode s_classInfo;
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    struct ClassNode { int unk0; void* parent; };
    struct GetClassInfo { static unsigned s_guard; };
    static ClassNode s_classInfo;
};

class IPaperdollLister {
public:
    virtual ~IPaperdollLister();
    virtual void OnPaperdollChanged() = 0;
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static GUICharGenBase::ClassNode s_classInfo;
    bool HandleMessage_CharGenResetCreatureMessage(const CharGenResetCreatureMessage& msg);
    void RegisterHandler_CharGenResetCreatureMessage();
};
}

// FUNCTION: 0x007388C0
void GUI::GUICharGen::RegisterHandler_CharGenResetCreatureMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICharGen, CharGenResetCreatureMessage> Handler;
    Handler* h = new Handler(&GUICharGen::HandleMessage_CharGenResetCreatureMessage);
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0) {
        CharGenResetCreatureMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenResetCreatureMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(&GUICharGen::s_classInfo, &CharGenResetCreatureMessage::s_classInfo, h);
}
