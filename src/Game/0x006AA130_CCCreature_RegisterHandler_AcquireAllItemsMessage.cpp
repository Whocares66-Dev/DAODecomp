// Candidate for 0x006AA1B0 CCCreature::RegisterHandler_AcquireAllItemsMessage.

#include "AcquireAllItemsMessage.h"  // verified class header (tools/adopt.py)
// The registry header declares an unrelated legacy sender with the namespace name.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class AcquireAllItemsMessage;

namespace Messages {



}



class CCObjectBase {
public:
    virtual void vf0();
};

class ItemPossessorBase {
public:
    virtual void vf0();
};

class CCCreature : public CCObjectBase, public ItemPossessorBase {
public:
    bool HandleMessage_AcquireAllItemsMessage(const AcquireAllItemsMessage& msg);
    void RegisterHandler_AcquireAllItemsMessage();
    static void* StaticClassInfo();
};

typedef bool (CCCreature::*HandlerFn)(const AcquireAllItemsMessage&);

inline Messages::Private::MessageHandler::MessageHandler() {}

class MemberFunctionMessageHandler : public Messages::Private::MessageHandler {
public:
    MemberFunctionMessageHandler(HandlerFn f) {
        *reinterpret_cast<HandlerFn*>(&handlerFn) = f;
    }
    virtual bool Handle(void* receiver, void* message);
};

void* operator_new(unsigned int size);

// FUNCTION: 0x006AA130
void CCCreature::RegisterHandler_AcquireAllItemsMessage()
{
    MemberFunctionMessageHandler* h = (MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0)
    {
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler(&CCCreature::HandleMessage_AcquireAllItemsMessage);
    }
    else
    {
        h = 0;
    }
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0)
    {
        AcquireAllItemsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireAllItemsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&AcquireAllItemsMessage::s_classInfo, (unsigned int)h);
}
