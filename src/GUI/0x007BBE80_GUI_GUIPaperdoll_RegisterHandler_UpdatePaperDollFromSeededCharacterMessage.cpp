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

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    int unk4;
};
template <class C>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (C::*f)(void*)) : fn_(f) {}
    bool (C::*fn_)(void*);
};
}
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

// keeps its own GUIPaperdoll: DIFFERS 0x007bbe80 GUI::GUIPaperdoll::RegisterHandler_UpdatePaperDollFromSeededCharacterMessage  (95 bytes, original 113)
class GUIPaperdoll : public SmartData::SmartObject, public SecondBase {
public:
    void RegisterHandler_UpdatePaperDollFromSeededCharacterMessage();
    bool HandleMessage_UpdatePaperDollFromSeededCharacterMessage(void* msg);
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

class UpdatePaperDollFromSeededCharacterMessage {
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
Messages::MessageClassNode UpdatePaperDollFromSeededCharacterMessage::s_classInfo;

// FUNCTION: 0x007BBE80
void GUI::GUIPaperdoll::RegisterHandler_UpdatePaperDollFromSeededCharacterMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll>* h = new Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll>(&GUI::GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage);
    UpdatePaperDollFromSeededCharacterMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUIPaperdoll::s_classInfo, &UpdatePaperDollFromSeededCharacterMessage::s_classInfo, h);
}
