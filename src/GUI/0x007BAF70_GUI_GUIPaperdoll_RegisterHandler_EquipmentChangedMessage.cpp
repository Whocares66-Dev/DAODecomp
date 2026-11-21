#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace GUI { class GUIPaperdoll; }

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

}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class __multiple_inheritance GUIPaperdoll : public Messages::MessageReceiver, public Messages::Observer {
public:
    char pad0[0x204];
    void RegisterHandler_EquipmentChangedMessage();
    bool HandleMessage_EquipmentChangedMessage(void* msg);
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode GUIPaperdoll::s_classInfo;
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIPaperdoll::*f)(void*)) : fn_(f) {}
    virtual ~MemberFunctionMessageHandler();
    bool (GUI::GUIPaperdoll::*fn_)(void*);
};
}
}

class EquipmentChangedMessage {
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
Messages::MessageClassNode EquipmentChangedMessage::s_classInfo;

// FUNCTION: 0x007BAF70
void GUI::GUIPaperdoll::RegisterHandler_EquipmentChangedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::GUIPaperdoll::HandleMessage_EquipmentChangedMessage);
    EquipmentChangedMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUIPaperdoll::s_classInfo, &EquipmentChangedMessage::s_classInfo, h);
}
