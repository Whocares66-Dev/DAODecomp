// Candidate for 0x006B9DD0 CCCreature::RegisterHandler_PlaySoundSetEntryMessage.
#include "PlaySoundSetEntryMessage.h"
// The registry's legacy sender facade is unrelated to the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static void* StaticClassInfo();
    bool HandleMessage_PlaySoundSetEntryMessage(const PlaySoundSetEntryMessage& msg);
    void RegisterHandler_PlaySoundSetEntryMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, PlaySoundSetEntryMessage, &CCCreature::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const PlaySoundSetEntryMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_PlaySoundSetEntryMessage;
}
extern int DAT_00c1d264;

// FUNCTION: 0x006B9DD0
void Registration::CCCreature::RegisterHandler_PlaySoundSetEntryMessage()
{
    Handler* handler = new Handler();
    if ((PlaySoundSetEntryMessage::GetType::s_guard & 1) == 0)
    {
        PlaySoundSetEntryMessage::GetType::s_guard |= 1;
        if ((DAT_00c1d264 & 1) == 0)
        {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PlaySoundSetEntryMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()), reinterpret_cast<unsigned int*>(&PlaySoundSetEntryMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
}
