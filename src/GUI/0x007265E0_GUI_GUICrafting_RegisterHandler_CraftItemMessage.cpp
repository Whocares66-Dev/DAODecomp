#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};

}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

struct ClassNode {
    int unk0;
    void* parent;
};

class GUICrafting : public GUIScene, public Messages::Observer {
public:
    virtual void OnNotify(void* message);
    void RegisterHandler_CraftItemMessage();
    bool HandleMessage_CraftItemMessage(void* message);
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
ClassNode GUICrafting::s_classInfo;
}

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICrafting::*f)(void*)) : fn_(f) {}
    bool (GUI::GUICrafting::*fn_)(void*);
};
}
}

class CraftItemMessage {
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
Messages::MessageClassNode CraftItemMessage::s_classInfo;

// FUNCTION: 0x007265E0
void GUI::GUICrafting::RegisterHandler_CraftItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::GUICrafting::HandleMessage_CraftItemMessage);
    CraftItemMessage::GetType();
    GUICrafting::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUICrafting::s_classInfo, &CraftItemMessage::s_classInfo, h);
}
