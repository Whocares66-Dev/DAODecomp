// The registry's global sender facade is unrelated to the message namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

// Supplement the base-message header with its type-initialization guard.
#define GameMessage() GameMessage() {} struct GetType { static unsigned int s_guard; }; void HeaderSupplement()
#include "ToggleFullPartySelectMessage.h"
#undef GameMessage

// Keep the receiver's existing multiple-inheritance layout.
#define CCParty CCPartyHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCParty

class CCPartyBaseA { public: int unk0; };
class CCPartyBaseB { public: int unk0; };
class CCParty : public CCPartyBaseA, public CCPartyBaseB {
public:
    static int* StaticClassInfo();
    void RegisterHandler_ToggleFullPartySelectMessage();
    bool HandleMessage_ToggleFullPartySelectMessage(const ToggleFullPartySelectMessage& msg);
};

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, ToggleFullPartySelectMessage, &CCParty::HandleMessage_ToggleFullPartySelectMessage> Handler;
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    *(bool (CCParty::**)(const ToggleFullPartySelectMessage&))(&handlerFn) = &CCParty::HandleMessage_ToggleFullPartySelectMessage;
}
} }

// FUNCTION: 0x006397B0
void CCParty::RegisterHandler_ToggleFullPartySelectMessage()
{
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if (!(ToggleFullPartySelectMessage::GetType::s_guard & 1)) {
        ToggleFullPartySelectMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleFullPartySelectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ToggleFullPartySelectMessage::s_classInfo, (unsigned int)h);
}
