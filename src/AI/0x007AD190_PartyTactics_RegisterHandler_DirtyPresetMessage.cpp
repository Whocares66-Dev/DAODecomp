// The registry's sender declaration predates the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "DirtyPresetMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

// Registration entry point for the receiver declared by the shared header.
namespace Registration {
class PartyTactics : public ::PartyTactics {
public:
    void RegisterHandler_DirtyPresetMessage();
    static void* StaticClassInfo();
    bool HandleMessage_DirtyPresetMessage(const DirtyPresetMessage& message);
};
}


typedef Messages::Private::MemberFunctionMessageHandler<Registration::PartyTactics, DirtyPresetMessage,
    &Registration::PartyTactics::HandleMessage_DirtyPresetMessage> DirtyPresetHandler;

template<> inline DirtyPresetHandler::MemberFunctionMessageHandler()
{
    union { bool (Registration::PartyTactics::*method)(const DirtyPresetMessage&); void* address; } fn;
    fn.method = &Registration::PartyTactics::HandleMessage_DirtyPresetMessage;
    struct MemberPointer { void* address; int adjustment; } value;
    value.address = fn.address;
    value.adjustment = 0;
    *reinterpret_cast<MemberPointer*>(&handlerFn) = value;
}

extern int DAT_00c389dc;
extern int DAT_00c1d264;

// FUNCTION: 0x007AD190
void Registration::PartyTactics::RegisterHandler_DirtyPresetMessage()
{
    DirtyPresetHandler* h = new DirtyPresetHandler();
    if ((DAT_00c389dc & 1) == 0) {
        DAT_00c389dc |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DirtyPresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DirtyPresetMessage::s_classInfo, (unsigned int)h);
}
