namespace Messages {
struct ClassInfo {
    void* unk0;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
class MessageReceiver {
public:
    static ClassInfo s_classInfo;
};
}

class UpdatePortraitMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace SmartData {
struct MIBaseA { virtual void BaseA(); };
struct MIBaseB { virtual void BaseB(); };
class SmartObject : public MIBaseA, public MIBaseB {
public:
    char pad0[0x1c - 8];
};
}

namespace GUI {
// keeps its own GUIPaperdoll: DIFFERS 0x007bc8e0 GUI::GUIPaperdoll::RegisterHandler_UpdatePortraitMessage  (107 bytes, original 113)
class GUIPaperdoll : public SmartData::SmartObject {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_UpdatePortraitMessage(void* msg);
    void RegisterHandler_UpdatePortraitMessage();
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIPaperdoll::*f)(void*)) : fn_(f) {}
    virtual ~MemberFunctionMessageHandler();
    virtual void Handle(void* msg);
    bool (GUI::GUIPaperdoll::*fn_)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* h);
};

Messages::ClassInfo UpdatePortraitMessage::s_classInfo;
Messages::ClassInfo GUI::GUIPaperdoll::s_classInfo;
unsigned UpdatePortraitMessage::GetType::s_guard;
unsigned GUI::GUIPaperdoll::GetClassInfo::s_guard;
Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo Messages::MessageReceiver::s_classInfo;

// FUNCTION: 0x007BC8E0
void GUI::GUIPaperdoll::RegisterHandler_UpdatePortraitMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::GUIPaperdoll::HandleMessage_UpdatePortraitMessage);
    if ((UpdatePortraitMessage::GetType::s_guard & 1) == 0) {
        UpdatePortraitMessage::GetType::s_guard = UpdatePortraitMessage::GetType::s_guard | 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIPaperdoll::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIPaperdoll::GetClassInfo::s_guard = GUI::GUIPaperdoll::GetClassInfo::s_guard | 1;
        GUI::GUIPaperdoll::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::GUIPaperdoll::s_classInfo, &UpdatePortraitMessage::s_classInfo, h);
}
