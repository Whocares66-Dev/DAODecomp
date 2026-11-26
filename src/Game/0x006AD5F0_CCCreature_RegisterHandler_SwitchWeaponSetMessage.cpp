// Candidate for 0x006AD5F0 CCCreature::RegisterHandler_SwitchWeaponSetMessage.
#include "SwitchWeaponSetMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "CCCreature.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

extern unsigned int DAT_00C1D264; // Messages::GameMessage type-initialization guard

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    bool HandleMessage_SwitchWeaponSetMessage(const SwitchWeaponSetMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_SwitchWeaponSetMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature,
    SwitchWeaponSetMessage, &CCCreature::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const SwitchWeaponSetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_SwitchWeaponSetMessage;
}

// FUNCTION: 0x006AD5F0
void Registration::CCCreature::RegisterHandler_SwitchWeaponSetMessage()
{
    Handler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if ((SwitchWeaponSetMessage::GetType::s_guard & 1) == 0) {
        SwitchWeaponSetMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SwitchWeaponSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SwitchWeaponSetMessage::s_classInfo, (unsigned int)h);
}

