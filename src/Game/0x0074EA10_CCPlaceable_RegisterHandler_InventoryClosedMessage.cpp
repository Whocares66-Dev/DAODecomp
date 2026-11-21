#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
class CCObject {
};



// keeps its own CCPlaceable: DIFFERS 0x0074ea10 CCPlaceable::RegisterHandler_InventoryClosedMessage  (108 bytes, original 114)
class CCPlaceable : public CCObject, public ItemPossessor {
public:
    static void* StaticClassInfo();
    bool HandleMessage_InventoryClosedMessage(int unused);
    void RegisterHandler_InventoryClosedMessage();
};

namespace Messages {
class ClassInfo {
public:
    int unk0;
    ClassInfo* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage : public Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (CCPlaceable::*f)(int)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler();
    bool (CCPlaceable::*fn)(int);
    int extra;
};
}

class MessageRegistry {
public:
    void Register(void* staticInfo, void* classInfo, void* handler);
};
}

class InventoryClosedMessage {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

void* operator_new(unsigned int size);

// FUNCTION: 0x0074EA10
void CCPlaceable::RegisterHandler_InventoryClosedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        bool (CCPlaceable::*mf)(int) = &CCPlaceable::HandleMessage_InventoryClosedMessage;
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(mf);
    } else {
        h = 0;
    }
    if ((InventoryClosedMessage::GetType::s_guard & 1) == 0) {
        InventoryClosedMessage::GetType::s_guard = InventoryClosedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        InventoryClosedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(StaticClassInfo(), &InventoryClosedMessage::s_classInfo, h);
}
