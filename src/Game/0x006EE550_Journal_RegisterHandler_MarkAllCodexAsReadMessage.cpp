// The registry header uses Messages as the name of its legacy sender class.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "MarkAllCodexAsReadMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
class Journal : public ::Journal {
public:
    bool HandleMessage_MarkAllCodexAsReadMessage(const MarkAllCodexAsReadMessage& message);
    void RegisterHandler_MarkAllCodexAsReadMessage();
    static Messages::ClassInfo* StaticClassInfo();
};
}

extern unsigned int DAT_00C35B20;
extern unsigned int DAT_00C1D264;

typedef Messages::Private::MemberFunctionMessageHandler<Journal, MarkAllCodexAsReadMessage,
    &Journal::HandleMessage> CodexHandler;

template<> inline CodexHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::Journal::*Callback)(const MarkAllCodexAsReadMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::Journal::HandleMessage_MarkAllCodexAsReadMessage;
}

// FUNCTION: 0x006EE550
void Registration::Journal::RegisterHandler_MarkAllCodexAsReadMessage()
{
    CodexHandler* handler = new CodexHandler();
    if ((DAT_00C35B20 & 1) == 0) {
        DAT_00C35B20 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MarkAllCodexAsReadMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&MarkAllCodexAsReadMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}
