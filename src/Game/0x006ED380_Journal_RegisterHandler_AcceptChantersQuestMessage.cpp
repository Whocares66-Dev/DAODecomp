#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "AcceptChantersQuestMessage.h"
// Isolate the registry's legacy sender and vector declarations.
#define Messages RegistryMessageSender
#define std RegistryStd
#include "MessageRegistry.h"
#undef std
#undef Messages
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
class Journal : public Messages::MessageReceiver, public Messages::Observer {
public:
    static Messages::ClassInfo* StaticClassInfo();
    bool HandleMessage_AcceptChantersQuestMessage(const AcceptChantersQuestMessage& message);
    void RegisterHandler_AcceptChantersQuestMessage();
    char pad0[0x1ec];
};
}

// Initialization guards for AcceptChantersQuestMessage and GameMessage, respectively.
extern unsigned int DAT_00C35B14;
extern unsigned int DAT_00C1D264;

typedef Messages::Private::MemberFunctionMessageHandler<Journal, AcceptChantersQuestMessage, &Journal::HandleMessage> QuestHandler;

template<> inline QuestHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::Journal::*Callback)(const AcceptChantersQuestMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::Journal::HandleMessage_AcceptChantersQuestMessage;
}

// FUNCTION: 0x006ED380
void Registration::Journal::RegisterHandler_AcceptChantersQuestMessage()
{
    QuestHandler* h = new QuestHandler();
    if ((DAT_00C35B14 & 1) == 0) {
        DAT_00C35B14 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcceptChantersQuestMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&AcceptChantersQuestMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
