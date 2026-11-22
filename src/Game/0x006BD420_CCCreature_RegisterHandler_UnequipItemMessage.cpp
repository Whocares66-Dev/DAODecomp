// Candidate for 0x006AA1B0 CCCreature::RegisterHandler_UnequipItemMessage.

// The registry's legacy send facade is a class, not the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// Expose the type-initialization guards without changing object layout.
#define s_classInfo s_classInfo; struct GetType { static unsigned int s_guard; }
#include "UnequipItemMessage.h"
#undef s_classInfo

#define UnequipItemMessage_GetType_guard UnequipItemMessage::GetType::s_guard
#define GameMessage_GetType_guard Messages::GameMessage::GetType::s_guard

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
    bool HandleMessage_UnequipItemMessage(const UnequipItemMessage& msg);
    void RegisterHandler_UnequipItemMessage();
    static void* StaticClassInfo();
};

typedef bool (CCCreature::*HandlerFn)(const UnequipItemMessage&);

class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    HandlerFn fn;
    MemberFunctionMessageHandler(HandlerFn f) : fn(f) {}
};

void* operator_new(unsigned int size);

// FUNCTION: 0x006BD420
void CCCreature::RegisterHandler_UnequipItemMessage()
{
    MemberFunctionMessageHandler* h = (MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0)
    {
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler(&CCCreature::HandleMessage_UnequipItemMessage);
    }
    else
    {
        h = 0;
    }
    if ((UnequipItemMessage_GetType_guard & 1) == 0)
    {
        UnequipItemMessage_GetType_guard |= 1;
        if ((GameMessage_GetType_guard & 1) == 0)
        {
            GameMessage_GetType_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UnequipItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&UnequipItemMessage::s_classInfo, (unsigned int)h);
}
