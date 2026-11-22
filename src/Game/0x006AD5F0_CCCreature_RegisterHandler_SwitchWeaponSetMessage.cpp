// Candidate for 0x006AD5F0 CCCreature::RegisterHandler_SwitchWeaponSetMessage.
#include "SwitchWeaponSetMessage.h"
// The registry's legacy sender declaration conflicts with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The receiver catalog supplies overloads, not the creature's class layout.
#define CCCreature CCCreatureCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCCreature

void* __cdecl operator_new(unsigned int size);
extern unsigned int DAT_00C1D264; // Messages::GameMessage type-initialization guard

class CCObjectStub { public: int pad0[0x10]; };
class ItemPossessorStub { public: int pad0[0x10]; };
class CCCreature : public CCObjectStub, public ItemPossessorStub {
public:
    bool HandleMessage_SwitchWeaponSetMessage(const SwitchWeaponSetMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_SwitchWeaponSetMessage();
};

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature,
    SwitchWeaponSetMessage, &CCCreature::HandleMessage_SwitchWeaponSetMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (CCCreature::*Callback)(const SwitchWeaponSetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCCreature::HandleMessage_SwitchWeaponSetMessage;
}

// FUNCTION: 0x006AD5F0
void CCCreature::RegisterHandler_SwitchWeaponSetMessage()
{
    Handler* h;
    void* mem = operator_new(0x10);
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

