#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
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

namespace SmartData {
class SmartObject {
public:
};
}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

struct SecondBase {
};

// keeps its own GUIPaperdoll: DIFFERS 0x007b3390 GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollRightMessage  (92 bytes, original 113)
class GUIPaperdoll : public SmartData::SmartObject, public SecondBase {
public:
    void RegisterHandler_RotatePaperdollRightMessage();
    void RegisterMessageHandlers();
    bool HandleMessage_RotatePaperdollRightMessage(void* msg);
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    __forceinline static void* GetClassInfoInline() {
        if ((GetClassInfo::s_guard & 1) == 0) {
            GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
            s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode GUIPaperdoll::s_classInfo;
int GUIPaperdoll::GetClassInfo::s_guard;
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIPaperdoll::*f)(void*)) : fn_(f) {}
    virtual void Handle(void* message);
    bool (GUI::GUIPaperdoll::*fn_)(void*);
};
}
}

class RotatePaperdollRightMessage {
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
Messages::MessageClassNode RotatePaperdollRightMessage::s_classInfo;

// FUNCTION: 0x007B3390
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollRightMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage);
    RotatePaperdollRightMessage::GetType();
    GetClassInfoInline();
    ((MessageRegistry*)this)->Register(&GUI::GUIPaperdoll::s_classInfo, &RotatePaperdollRightMessage::s_classInfo, h);
}
