// Candidate for 0x006AA1B0 CCCreature::RegisterHandler_AcquireItemMessage.

#include "AcquireItemMessage.h"  // verified class header (tools/adopt.py)
// The registry header uses Messages for its legacy sender class.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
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
    bool HandleMessage_AcquireItemMessage(const AcquireItemMessage& msg);
    void RegisterHandler_AcquireItemMessage();
    static void* StaticClassInfo();
};

typedef bool (CCCreature::*HandlerFn)(const AcquireItemMessage&);

inline Messages::Private::MessageHandler::MessageHandler() {}

class MemberFunctionMessageHandler : public Messages::Private::MessageHandler {
public:
    MemberFunctionMessageHandler(HandlerFn f) {
        *reinterpret_cast<HandlerFn*>(&handlerFn) = f;
    }
    virtual bool Handle(void* receiver, void* message);
};

void* operator_new(unsigned int size);

// FUNCTION: 0x006AA0B0
void CCCreature::RegisterHandler_AcquireItemMessage()
{
    MemberFunctionMessageHandler* h = (MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0)
    {
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler(&CCCreature::HandleMessage_AcquireItemMessage);
    }
    else
    {
        h = 0;
    }
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0)
    {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&AcquireItemMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
