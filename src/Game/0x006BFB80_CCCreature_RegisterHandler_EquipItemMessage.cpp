#include "ItemPossessor.h"
// The registry's legacy sender class conflicts with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "EquipItemMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Registration {
class CCCreature : public ::CCCreature {
public:
    bool HandleMessage_EquipItemMessage(const EquipItemMessage&);
    void RegisterHandler_EquipItemMessage();
    static unsigned int* StaticClassInfo();
};
}
extern unsigned int DAT_00C35548; // EquipItemMessage::GetType guard
extern unsigned int DAT_00C1D264; // GameMessage::GetType guard
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, EquipItemMessage, &CCCreature::HandleMessage> EquipHandler;
template<> inline EquipHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const EquipItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_EquipItemMessage;
}

// FUNCTION: 0x006BFB80
void Registration::CCCreature::RegisterHandler_EquipItemMessage()
{
    EquipHandler* handler = new EquipHandler();
    if ((DAT_00C35548 & 1) == 0)
    {
        DAT_00C35548 |= 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EquipItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&EquipItemMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
}
