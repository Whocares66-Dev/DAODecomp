// Candidate for 0x00753FA0 CCItem::RegisterHandler_RepairItemMessage.
// The registry's legacy Send facade predates the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "RepairItemMessage.h"
// This unit needs the complete multiple-inheritance receiver declaration below.
#define CCItem CCItemReceiverDeclaration
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCItem

class Base1 { public: virtual void Slot0(); };
class Base2 { public: virtual void Slot0(); };
class CCItem : public Base1, public Base2 {
public:
    static void* StaticClassInfo();
    bool HandleMessage_RepairItemMessage(const RepairItemMessage&);
    void RegisterHandler_RepairItemMessage();
};

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<CCItem, RepairItemMessage, &CCItem::HandleMessage_RepairItemMessage>::MemberFunctionMessageHandler()
{
    typedef bool (CCItem::*Function)(const RepairItemMessage&);
    *reinterpret_cast<Function*>(&handlerFn) = &CCItem::HandleMessage_RepairItemMessage;
}
}}

// FUNCTION: 0x00753FA0
void CCItem::RegisterHandler_RepairItemMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<CCItem, RepairItemMessage, &CCItem::HandleMessage_RepairItemMessage> Handler;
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
