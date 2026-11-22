// Candidate for 0x006AD670 CCCreature::RegisterHandler_SwitchWeaponSetNowMessage.
#include "SwitchWeaponSetNowMessage.h"
// Avoid the registry header's unrelated legacy sender name.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static bool HandleMessage_SwitchWeaponSetNowMessage(void* self, const SwitchWeaponSetNowMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_SwitchWeaponSetNowMessage();
};
}

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

struct HandlerThunk {
    void* fn;
    int adj;
};

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, SwitchWeaponSetNowMessage, &CCCreature::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    HandlerThunk t;
    t.fn = (void*)&Registration::CCCreature::HandleMessage_SwitchWeaponSetNowMessage;
    t.adj = 0;
    *reinterpret_cast<HandlerThunk*>(&handlerFn) = t;
}

// FUNCTION: 0x006AD670
void Registration::CCCreature::RegisterHandler_SwitchWeaponSetNowMessage()
{
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        new (h) Handler();
    } else {
        h = 0;
    }
    if ((SwitchWeaponSetNowMessage::GetType::s_guard & 1) == 0) {
        SwitchWeaponSetNowMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SwitchWeaponSetNowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()), reinterpret_cast<unsigned int*>(&SwitchWeaponSetNowMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
