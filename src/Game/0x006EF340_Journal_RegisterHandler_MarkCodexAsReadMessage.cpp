// Disambiguate the legacy send facade from the Messages namespace.
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"
#undef Messages
#include "MarkCodexAsReadMessage.h"
#define Journal JournalReceiverDeclaration
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef Journal

void* operator_new(unsigned int size);
class JournalBaseA { public: virtual ~JournalBaseA(); int padA[3]; };
class JournalBaseB { public: virtual ~JournalBaseB(); int padB[3]; };
class Journal : public JournalBaseA, public JournalBaseB {
public:
    void RegisterHandler_MarkCodexAsReadMessage();
    static void* StaticClassInfo();
    bool HandleMessage_MarkCodexAsReadMessage(const MarkCodexAsReadMessage& message);
};
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<Journal, MarkCodexAsReadMessage,
    &Journal::HandleMessage_MarkCodexAsReadMessage> CodexHandler;
// FUNCTION: 0x006EF340
void Journal::RegisterHandler_MarkCodexAsReadMessage()
{
    CodexHandler* h = (CodexHandler*)operator_new(0x10);
    if (h != 0) {
        h->CodexHandler::MemberFunctionMessageHandler();
        typedef bool (Journal::*Member)(const MarkCodexAsReadMessage&);
        *(Member*)&h->handlerFn = &Journal::HandleMessage_MarkCodexAsReadMessage;
    } else {
        h = 0;
    }
    if ((MarkCodexAsReadMessage::GetType::s_guard & 1) == 0) {
        MarkCodexAsReadMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MarkCodexAsReadMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)Journal::StaticClassInfo(), (unsigned int*)&MarkCodexAsReadMessage::s_classInfo, (unsigned int)h);
}
