// The registry header also declares a global sender facade named Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "DisplayFloatyMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_DisplayFloatyMessage(const DisplayFloatyMessage& message);
    void RegisterHandler_DisplayFloatyMessage();
};
}

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* storage) { return storage; }
inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, DisplayFloatyMessage, &CCCreature::HandleMessage> DisplayFloatyHandler;

template<> inline DisplayFloatyHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const DisplayFloatyMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_DisplayFloatyMessage;
}

// FUNCTION: 0x006AA230
void Registration::CCCreature::RegisterHandler_DisplayFloatyMessage()
{
    DisplayFloatyHandler* h = (DisplayFloatyHandler*)operator_new(0x10);
    if (h != 0) {
        new (h) DisplayFloatyHandler();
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
    ((MessageRegistry*)this)->Register(StaticClassInfo(), (unsigned int*)&DisplayFloatyMessage::s_classInfo, (unsigned int)h);
}
