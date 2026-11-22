#include "ToggleRunWalkMessage.h"
// The registry header also declares a legacy sender class named Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// Use the executable's name for the receiver overload instantiated here.
#define HandleMessage HandleMessage_ToggleRunWalkMessage
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage

namespace Registration {
class CCParty : public ::CCParty {
public:
    static int* StaticClassInfo();
    void RegisterHandler_ToggleRunWalkMessage();
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCParty, ToggleRunWalkMessage, &CCParty::HandleMessage_ToggleRunWalkMessage> ToggleRunWalkHandler;

template<> inline ToggleRunWalkHandler::MemberFunctionMessageHandler()
{
    typedef bool (CCParty::*Callback)(const ToggleRunWalkMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCParty::HandleMessage_ToggleRunWalkMessage;
}

// FUNCTION: 0x00630A60
void Registration::CCParty::RegisterHandler_ToggleRunWalkMessage()
{
    ToggleRunWalkHandler* h;
    void* mem = operator_new(sizeof(ToggleRunWalkHandler));
    if (mem != 0) {
        h = new (mem) ToggleRunWalkHandler();
    } else {
        h = 0;
    }
    if (!(ToggleRunWalkMessage::GetType::s_guard & 1)) {
        ToggleRunWalkMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleRunWalkMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ToggleRunWalkMessage::s_classInfo, (unsigned int)h);
}
