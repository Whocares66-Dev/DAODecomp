// Candidate for 0x006B9E50 CCCreature::RegisterHandler_HideAbilityHeaderMessage.

#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
#include "HideAbilityHeaderMessage.h"
// The registry's legacy sender declaration conflicts with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The receiver catalog supplies overloads, not the creature's class layout.
#define CCCreature CCCreatureCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCCreature

class CCObject {
public:
    virtual void vf0();
};

class CCCreature : public CCObject, public ItemPossessor {
public:
    static void* StaticClassInfo();
    bool HandleMessage_HideAbilityHeaderMessage(const HideAbilityHeaderMessage& msg);
    void RegisterHandler_HideAbilityHeaderMessage();
};

void* operator_new(unsigned int size);
extern unsigned int DAT_00C1D264; // Messages::GameMessage type-initialization guard
__forceinline void* operator new(unsigned int, void* storage) { return storage; }
inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature,
    HideAbilityHeaderMessage, &CCCreature::HandleMessage_HideAbilityHeaderMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (CCCreature::*Callback)(const HideAbilityHeaderMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCCreature::HandleMessage_HideAbilityHeaderMessage;
}

// FUNCTION: 0x006B9E50
void CCCreature::RegisterHandler_HideAbilityHeaderMessage()
{
    Handler* h = (Handler*)operator_new(0x10);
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
