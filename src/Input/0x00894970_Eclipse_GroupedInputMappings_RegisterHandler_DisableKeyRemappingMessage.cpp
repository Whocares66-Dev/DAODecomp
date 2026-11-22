// The registry header also declares a legacy sender named Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "DisableKeyRemappingMessage.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace InputRegistration {
class GroupedInputMappings : public Eclipse::GroupedInputMappings {
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_DisableKeyRemappingMessage(const DisableKeyRemappingMessage& message);
    void RegisterHandler_DisableKeyRemappingMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<InputRegistration::GroupedInputMappings,
    DisableKeyRemappingMessage, &InputRegistration::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (InputRegistration::GroupedInputMappings::*Method)(const DisableKeyRemappingMessage&);
    union { Method method; void* address; } fn;
    fn.method = &InputRegistration::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage;
    struct MemberPointer { void* address; int adjustment; } value;
    value.address = fn.address;
    value.adjustment = 0;
    *reinterpret_cast<MemberPointer*>(&handlerFn) = value;
}
extern int DAT_00c37ab0;
extern int DAT_00c1d264;

// FUNCTION: 0x00894970
void InputRegistration::GroupedInputMappings::RegisterHandler_DisableKeyRemappingMessage()
{
    Handler* h = new Handler();
    if ((DAT_00c37ab0 & 1) == 0) {
        DAT_00c37ab0 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisableKeyRemappingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), (unsigned int*)&DisableKeyRemappingMessage::s_classInfo, (unsigned int)h);
}
