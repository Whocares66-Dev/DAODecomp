#include "Messages/Private/MessageHandler.h"
#define ConversationData ConversationDataHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef ConversationData
#include "SelectResponseMessage.h"

// The registry's legacy sender class shares the messaging namespace's name.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

extern unsigned int DAT_00C1D264;

class ConversationData : public ConversationDataHandlerInterface {
public:
    bool HandleMessage(const SelectResponseMessage& message);
    static void* StaticMessageReceiverType();
    void RegisterHandler_SelectResponseMessage();
};

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

// FUNCTION: 0x00690310
void ConversationData::RegisterHandler_SelectResponseMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<ConversationData, SelectResponseMessage,
        &ConversationData::HandleMessage> Handler;
    Handler* handler = (Handler*)operator_new(sizeof(Handler));
    if (handler) {
        handler->Handler::MemberFunctionMessageHandler();
        typedef bool (ConversationData::*Callback)(const SelectResponseMessage&);
        *reinterpret_cast<Callback*>(&handler->handlerFn) = &ConversationData::HandleMessage;
    } else {
        handler = 0;
    }
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0) {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)StaticMessageReceiverType(),
        (unsigned int*)&SelectResponseMessage::s_classInfo, (unsigned int)handler);
}
