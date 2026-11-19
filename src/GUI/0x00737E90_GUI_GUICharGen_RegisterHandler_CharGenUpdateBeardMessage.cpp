// Candidate for 0x00737E90 GUI::GUICharGen::RegisterHandler_CharGenUpdateBeardMessage.

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

void* operator_new(unsigned int size);

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    static void* GetClassInfo();
};
}

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};

class Message {
public:
    static MessageClassNode s_classInfo;
};

class GameMessage : public Message {
public:
    static MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

class CharGenUpdateBeardMessage : public GameMessage {
public:
    static MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GameMessage::GetType();
        }
        return &s_classInfo;
    }
};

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
    MemberFunctionMessageHandler() : fn_(F) {}
    virtual void Handle(void* message) {}
    bool (C::*fn_)(const M&);
};
}
}

namespace GUI {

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

class IPaperdollLister {
public:
    virtual ~IPaperdollLister();
    virtual void OnPaperdollChanged();
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_CharGenUpdateBeardMessage(const Messages::CharGenUpdateBeardMessage& msg);
    void RegisterHandler_CharGenUpdateBeardMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUICharGenBase::GetClassInfo();
            s_classInfo.parent = &GUICharGenBase::s_classInfo;
        }
        return &s_classInfo;
    }
};

}

// FUNCTION: 0x00737E90
void GUI::GUICharGen::RegisterHandler_CharGenUpdateBeardMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUICharGen, Messages::CharGenUpdateBeardMessage, &GUICharGen::HandleMessage_CharGenUpdateBeardMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUICharGen, Messages::CharGenUpdateBeardMessage, &GUICharGen::HandleMessage_CharGenUpdateBeardMessage>();
    Messages::CharGenUpdateBeardMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUICharGen::s_classInfo, &Messages::CharGenUpdateBeardMessage::s_classInfo, h);
}
