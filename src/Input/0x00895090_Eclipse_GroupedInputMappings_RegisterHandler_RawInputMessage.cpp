#include "RawInputMessage.h"  // verified class header (tools/adopt.py)
namespace RegistryDeclarations {
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
}
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)

namespace Eclipse {
namespace Registration {
class GroupedInputMappings : public Eclipse::GroupedInputMappings {
public:
    static void* StaticClassInfo();
    bool HandleRawInput(const RawInputMessage& message);
    void RegisterHandler_RawInputMessage();
};
}
}

struct InputMemberPointer {
    bool (Messages::Private::Target::*function)(void*);
    int adjustment;
};

inline Messages::Private::MessageHandler::MessageHandler() {}

template<>
inline Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, RawInputMessage,
    &Eclipse::GroupedInputMappings::HandleMessage>::MemberFunctionMessageHandler()
{
    union {
        bool (Eclipse::Registration::GroupedInputMappings::*member)(const RawInputMessage&);
        InputMemberPointer parts;
    } pointer;
    pointer.member = &Eclipse::Registration::GroupedInputMappings::HandleRawInput;
    *reinterpret_cast<InputMemberPointer*>(&handlerFn) = pointer.parts;
}

// FUNCTION: 0x00895090
void Eclipse::Registration::GroupedInputMappings::RegisterHandler_RawInputMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, RawInputMessage, &Eclipse::GroupedInputMappings::HandleMessage> Handler;
    Handler* h = new Handler();
    if (!(RawInputMessage::GetType::s_guard & 1)) {
        RawInputMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RawInputMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((RegistryDeclarations::MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&RawInputMessage::s_classInfo, (unsigned int)h);
}
