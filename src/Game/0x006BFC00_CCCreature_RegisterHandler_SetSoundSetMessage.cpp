// Candidate for 0x006BFC00 CCCreature::RegisterHandler_SetSoundSetMessage.
#include "SetSoundSetMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class MessageRegistry {
public:
    void Register(void* classInfoBase, ClassInfo* classInfo, void* handler);
};
}

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static void* StaticClassInfo();
    bool HandleMessage_SetSoundSetMessage(void* msg);
    void RegisterHandler_SetSoundSetMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, SetSoundSetMessage, &CCCreature::HandleMessage> SoundSetHandler;

template<> inline SoundSetHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(void*);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_SetSoundSetMessage;
}

// FUNCTION: 0x006BFC00
void Registration::CCCreature::RegisterHandler_SetSoundSetMessage()
{
    SoundSetHandler* h =
        (SoundSetHandler*)operator_new(0x10);
    if (h != 0)
    {
        new (h) SoundSetHandler();
    }
    else
    {
        h = 0;
    }
    if ((SetSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        SetSoundSetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &SetSoundSetMessage::s_classInfo, h);
}

