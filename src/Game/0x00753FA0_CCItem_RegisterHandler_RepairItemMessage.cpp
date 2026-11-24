// Candidate for 0x00753FA0 CCItem::RegisterHandler_RepairItemMessage.
#include "MessageRegistry.h"
#include "RepairItemMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "CCItem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCItem : public ::CCItem {
public:
    static void* StaticClassInfo();
    bool HandleMessage_RepairItemMessage(const RepairItemMessage& msg);
    void RegisterHandler_RepairItemMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem,
    RepairItemMessage, &CCItem::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCItem::*Callback)(const RepairItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCItem::HandleMessage_RepairItemMessage;
}

// FUNCTION: 0x00753FA0
void Registration::CCItem::RegisterHandler_RepairItemMessage()
{
    Handler* h = new Handler();
    if ((RepairItemMessage::GetType::s_guard & 1) == 0) {
        RepairItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RepairItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&RepairItemMessage::s_classInfo, (unsigned int)h);
}
