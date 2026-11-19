#include <windows.h>

namespace Messages {
struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage {
public:
    struct GetType {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};
}

class AcquireItemMessage {
public:
    struct GetType {
        static int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

class CCObjectStub {
public:
    virtual void vf00();
};

class ItemPossessorStub {
public:
    int unk;
};

class __multiple_inheritance CCPlaceable : public CCObjectStub, public ItemPossessorStub {
public:
    int pad0[0x120 / 4];
    int position[0x10 / 4];
    int orientation[0x10 / 4];
    bool HandleMessage_AcquireItemMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_AcquireItemMessage();
};

namespace Messages {
namespace Private {
template <class T, class M, bool (T::*F)(void*)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    bool (T::*fn)(void*);
    MemberFunctionMessageHandler() : fn(F) {}
};
}
}

// FUNCTION: 0x0074FDB0
void CCPlaceable::RegisterHandler_AcquireItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CCPlaceable, AcquireItemMessage, &CCPlaceable::HandleMessage_AcquireItemMessage>* h = new Messages::Private::MemberFunctionMessageHandler<CCPlaceable, AcquireItemMessage, &CCPlaceable::HandleMessage_AcquireItemMessage>();
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0) {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(StaticClassInfo(), &AcquireItemMessage::s_classInfo, h);
}
