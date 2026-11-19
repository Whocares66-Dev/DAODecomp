class CItem {
public:
    virtual ~CItem();
    virtual void SetBaseItem(unsigned short baseItemId);
};

class CCObject {
public:
    int pad0[0x10 / 4];
};

class CCItem : public CCObject, public CItem {
public:
    static void* StaticClassInfo();
    bool HandleMessage_AttachRuneToItemMessage(void* message);
    void RegisterHandler_AttachRuneToItemMessage();
};

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class Message {
public:
    static int s_classInfo;
};
namespace GameMessage {
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    extern ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class AttachRuneToItemMessage {
public:
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (CCItem::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (CCItem::*fn)(void*);
};
}
}

// FUNCTION: 0x00759E50
void CCItem::RegisterHandler_AttachRuneToItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&CCItem::HandleMessage_AttachRuneToItemMessage);
    } else {
        h = 0;
    }
    if (!(AttachRuneToItemMessage::GetType::s_guard & 1)) {
        AttachRuneToItemMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = (int*)&Messages::Message::s_classInfo;
        }
        AttachRuneToItemMessage::s_classInfo.parent = (int*)&Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &AttachRuneToItemMessage::s_classInfo, h);
}
