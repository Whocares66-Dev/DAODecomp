// Candidate for 0x007B3410 GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollCameraMessage.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

struct ClassNode {
    void* unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};


}

class RotatePaperdollCameraMessage {
public:
    struct GetType {
        static int s_guard;
    };
    static ClassNode s_classInfo;
};

namespace GUI {
// keeps its own GUIPaperdoll: DIFFERS 0x007b3410 GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollCameraMessage  (107 bytes, original 113)
class GUIPaperdoll : public Messages::MessageReceiver, public Messages::Observer {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_RotatePaperdollCameraMessage(void* msg);
    void RegisterHandler_RotatePaperdollCameraMessage();
    static ClassNode s_classInfo;
};
}

namespace Messages {
namespace Private {
struct MemberFunctionMessageHandler {
    MemberFunctionMessageHandler(bool (GUI::GUIPaperdoll::*f)(void*)) : handler(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    virtual bool Invoke(void* msg);
    bool (GUI::GUIPaperdoll::*handler)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(ClassNode* owner, ClassNode* info, void* handler);
};

// FUNCTION: 0x007B3410
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollCameraMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GUI::GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage);
    } else {
        h = 0;
    }
    if (!(RotatePaperdollCameraMessage::GetType::s_guard & 1)) {
        RotatePaperdollCameraMessage::GetType::s_guard |= 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUIPaperdoll::GetClassInfo::s_guard & 1)) {
        GUI::GUIPaperdoll::GetClassInfo::s_guard |= 1;
        GUI::GUIPaperdoll::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::GUIPaperdoll::s_classInfo, &RotatePaperdollCameraMessage::s_classInfo, h);
}
