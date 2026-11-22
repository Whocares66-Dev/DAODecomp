// Candidate for 0x006AA2B0 CCCreature::RegisterHandler_SetQuickslotMessage.
#include "SetQuickslotMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class MessageRegistry {
public:
    void Register(void* classInfoBase, ClassInfo* classInfo, void* handler);
};
}

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static void* StaticClassInfo();
    bool HandleMessage_SetQuickslotMessage(void* msg);
    void RegisterHandler_SetQuickslotMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, SetQuickslotMessage, &CCCreature::HandleMessage> QuickslotHandler;

template<> inline QuickslotHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(void*);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_SetQuickslotMessage;
}

// FUNCTION: 0x006AA2B0
void Registration::CCCreature::RegisterHandler_SetQuickslotMessage()
{
    QuickslotHandler* h =
        (QuickslotHandler*)operator_new(0x10);
    if (h != 0)
    {
        new (h) QuickslotHandler();
    }
    else
    {
        h = 0;
    }
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0)
    {
        SetQuickslotMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetQuickslotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &SetQuickslotMessage::s_classInfo, h);
}
