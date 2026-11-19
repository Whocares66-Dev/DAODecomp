namespace GUI { class GUICharGen; }
class CharGenSelectAppearanceAndSoundSetMessage;

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};
class GameMessage {
public:
    static MessageClassNode s_classInfo;
    __forceinline static void GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
    }
};
MessageClassNode GameMessage::s_classInfo;

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
    int unk4;
};
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (C::*f)(const M&)) : fn_(f) {}
    bool (C::*fn_)(const M&);
};
}
}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
ClassNode GUICharGenBase::s_classInfo;

class IPaperdollLister {
public:
    virtual ~IPaperdollLister();
    virtual void OnPaperdollChanged();
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUICharGenBase::GetClassInfo();
            s_classInfo.parent = &GUICharGenBase::s_classInfo;
        }
        return &s_classInfo;
    }
    void RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage();
    bool HandleMessage_CharGenSelectAppearanceAndSoundSetMessage(const ::CharGenSelectAppearanceAndSoundSetMessage& msg);
};
ClassNode GUICharGen::s_classInfo;
}

class CharGenSelectAppearanceAndSoundSetMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            Messages::GameMessage::GetType();
            s_classInfo.parent = &Messages::GameMessage::s_classInfo;
        }
        return &s_classInfo;
    }
};
Messages::MessageClassNode CharGenSelectAppearanceAndSoundSetMessage::s_classInfo;

// FUNCTION: 0x00737D30
void GUI::GUICharGen::RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUICharGen, CharGenSelectAppearanceAndSoundSetMessage,
        &GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUICharGen, CharGenSelectAppearanceAndSoundSetMessage,
        &GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage>(&GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage);
    CharGenSelectAppearanceAndSoundSetMessage::GetType();
    GUICharGen::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectAppearanceAndSoundSetMessage::s_classInfo, h);
}
