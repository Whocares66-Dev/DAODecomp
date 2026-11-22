// The registry header uses Messages for its global sender facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "SelectPreviousCharacterMessage.h"
#define CCParty CCPartyHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCParty

class CCParty : public CCPartyHandlerInterface {
public:
    bool HandleMessage(const SelectPreviousCharacterMessage& message);
    static int* StaticClassInfo();
    void RegisterHandler_SelectPreviousCharacterMessage();
};

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

typedef bool (CCParty::*PartyHandler)(const SelectPreviousCharacterMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<CCParty, SelectPreviousCharacterMessage, &CCParty::HandleMessage> Handler;
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    *reinterpret_cast<PartyHandler*>(&handlerFn) = &CCParty::HandleMessage;
}
} }

// FUNCTION: 0x00639730
void CCParty::RegisterHandler_SelectPreviousCharacterMessage()
{
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if (!(SelectPreviousCharacterMessage::GetType::s_guard & 1)) {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()), reinterpret_cast<unsigned int*>(&SelectPreviousCharacterMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
