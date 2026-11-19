#include <windows.h>

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class DisplayFloatyMessage;

void* __cdecl operator_new(unsigned int size);

class MessageRegistry {
public:
    void Register(void* staticInfo, void* classInfo, void* handler);
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

class DisplayFloatyMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class CCObjectBase {
public:
    virtual void vf00();
};
class ItemPossessorBase {
public:
    virtual void vf00();
};

// keeps its own CCPlaceable: DIFFERS 0x0074e990 CCPlaceable::RegisterHandler_DisplayFloatyMessage  (108 bytes, original 114)
class CCPlaceable : public CCObjectBase, public ItemPossessorBase {
public:
    int pad0[0x6F0 / 4];
    static void* StaticClassInfo();
    bool HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage* msg);
    void RegisterHandler_DisplayFloatyMessage();
};

namespace Messages {
namespace Private {
template <class C, class M, bool (C::*F)(M*)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() : handler(F) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (C::*handler)(M*);
};
}
}

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, DisplayFloatyMessage, &CCPlaceable::HandleMessage_DisplayFloatyMessage> DisplayFloatyHandler;

// FUNCTION: 0x0074E990
void CCPlaceable::RegisterHandler_DisplayFloatyMessage()
{
    DisplayFloatyHandler* h = (DisplayFloatyHandler*)operator_new(0x10);
    if (h != 0) {
        h->DisplayFloatyHandler::MemberFunctionMessageHandler();
    } else {
        h = 0;
    }
    if ((DisplayFloatyMessage::GetType::s_guard & 1) == 0) {
        DisplayFloatyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayFloatyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(CCPlaceable::StaticClassInfo(), &DisplayFloatyMessage::s_classInfo, h);
}
