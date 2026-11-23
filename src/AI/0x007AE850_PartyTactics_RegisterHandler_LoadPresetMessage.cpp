#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "LoadPresetMessage.h"
// These legacy declarations name unrelated sender and vector types.
#define Messages RegistryMessageSender
#define vector RegistryVector
#define std RegistryContainers
#include "MessageRegistry.h"
#undef std
#undef vector
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The specialization catalog also declares a minimal receiver interface.
#define PartyTactics PartyTacticsHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PartyTactics

class PartyTactics : public Messages::MessageReceiver, public Messages::Observer {
public:
    static Messages::ClassInfo s_classInfo;
    static void* StaticClassInfo();
    bool HandleMessage_LoadPresetMessage(const LoadPresetMessage& message);
    void RegisterHandler_LoadPresetMessage();
};

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

// FUNCTION: 0x007AE850
void PartyTactics::RegisterHandler_LoadPresetMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, LoadPresetMessage, &PartyTactics::HandleMessage_LoadPresetMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        *(bool (PartyTactics::**)(const LoadPresetMessage&))(&h->handlerFn) = &PartyTactics::HandleMessage_LoadPresetMessage;
    } else {
        h = 0;
    }
    if ((LoadPresetMessage::GetType::s_guard & 1) == 0) {
        LoadPresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadPresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&LoadPresetMessage::s_classInfo, (unsigned int)h);
}
