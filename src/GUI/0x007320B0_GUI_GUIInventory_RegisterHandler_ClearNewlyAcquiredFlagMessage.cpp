void* __cdecl operator_new(unsigned int size);

class ClearNewlyAcquiredFlagMessage;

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
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
}
}

struct ClassNode {
    int unk0;
    void* parent;
};

class ClearNewlyAcquiredFlagMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
Messages::MessageClassNode ClearNewlyAcquiredFlagMessage::s_classInfo;

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class StubBaseB { public: virtual void OnNotify(void* message); int unkB; };

class __multiple_inheritance GUIInventory : public GUIScene, public StubBaseB {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_ClearNewlyAcquiredFlagMessage(const ClearNewlyAcquiredFlagMessage& msg);
    void RegisterHandler_ClearNewlyAcquiredFlagMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
ClassNode GUIInventory::s_classInfo;
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIInventory::*f)(const ClearNewlyAcquiredFlagMessage&)) : fn_(f) {}
    int unk4;
    bool (GUI::GUIInventory::*fn_)(const ClearNewlyAcquiredFlagMessage&);
};
}
}

// FUNCTION: 0x007320B0
void GUI::GUIInventory::RegisterHandler_ClearNewlyAcquiredFlagMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage);
    ClearNewlyAcquiredFlagMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUIInventory::s_classInfo, &ClearNewlyAcquiredFlagMessage::s_classInfo, h);
}
