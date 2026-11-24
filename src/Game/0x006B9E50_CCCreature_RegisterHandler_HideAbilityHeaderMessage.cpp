// Candidate for 0x006B9E50 CCCreature::RegisterHandler_HideAbilityHeaderMessage.

#include "MessageRegistry.h"
#include "HideAbilityHeaderMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "CCCreature.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

extern unsigned int DAT_00C1D264; // Messages::GameMessage type-initialization guard

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static void* StaticClassInfo();
    bool HandleMessage_HideAbilityHeaderMessage(const HideAbilityHeaderMessage& msg);
    void RegisterHandler_HideAbilityHeaderMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature,
    HideAbilityHeaderMessage, &CCCreature::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const HideAbilityHeaderMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_HideAbilityHeaderMessage;
}

// FUNCTION: 0x006B9E50
void Registration::CCCreature::RegisterHandler_HideAbilityHeaderMessage()
{
    Handler* h = (Handler*)::operator new(0x10);
    if (h != 0)
        new (h) Handler();
    else
        h = 0;
    if ((HideAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        HideAbilityHeaderMessage::GetType::s_guard = HideAbilityHeaderMessage::GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideAbilityHeaderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&HideAbilityHeaderMessage::s_classInfo, (unsigned int)h);
}
