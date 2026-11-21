#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
struct ClassNode {
    int unk0;
    ClassNode* parent;
};

class MessageRegistry {
public:
    void Register(ClassNode* owner, ClassNode* msgClass, void* handler);
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};
class MessageReceiver {
public:
    static ClassNode s_classInfo;
};

}

namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void OnNotifierDestroyed();
};
}

namespace GUI {
// keeps its own GUIPaperdoll: DIFFERS 0x007b3310 GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollLeftMessage  (107 bytes, original 113)
class GUIPaperdoll : public SmartData::SmartObject {
public:
    bool HandleMessage_RotatePaperdollLeftMessage(void* msg);
    void RegisterHandler_RotatePaperdollLeftMessage();
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIPaperdoll::*f)(void*)) : fn(f) {}
    bool (GUI::GUIPaperdoll::*fn)(void*);
};
}
}

class RotatePaperdollLeftMessage {
public:
    static ClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

// FUNCTION: 0x007B3310
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollLeftMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage);
    if ((RotatePaperdollLeftMessage::GetType::s_guard & 1) == 0) {
        RotatePaperdollLeftMessage::GetType::s_guard = RotatePaperdollLeftMessage::GetType::s_guard | 1;
        RotatePaperdollLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIPaperdoll::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIPaperdoll::GetClassInfo::s_guard = GUI::GUIPaperdoll::GetClassInfo::s_guard | 1;
        GUI::GUIPaperdoll::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::GUIPaperdoll::s_classInfo, &RotatePaperdollLeftMessage::s_classInfo, h);
}
