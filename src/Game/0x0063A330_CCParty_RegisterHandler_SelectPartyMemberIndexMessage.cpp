#include "SelectPartyMemberIndexMessage.h"
// The registry header uses this name for its legacy sender class.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#define CCParty CCPartyCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCParty

class CCPartyBaseA { public: int unk0; };
class CCPartyBaseB { public: int unk0; };
class CCParty : public CCPartyBaseA, public CCPartyBaseB {
public:
    static int* StaticClassInfo();
    void RegisterHandler_SelectPartyMemberIndexMessage();
    bool HandleMessage_SelectPartyMemberIndexMessage(const SelectPartyMemberIndexMessage& message);
};

extern unsigned int DAT_00C1D264; // Messages::GameMessage type-initialization guard
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCParty, SelectPartyMemberIndexMessage, &CCParty::HandleMessage_SelectPartyMemberIndexMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (CCParty::*Callback)(const SelectPartyMemberIndexMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCParty::HandleMessage_SelectPartyMemberIndexMessage;
}

// FUNCTION: 0x0063A330
void CCParty::RegisterHandler_SelectPartyMemberIndexMessage()
{
    Handler* h;
    void* mem = operator_new(sizeof(Handler));
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if (!(SelectPartyMemberIndexMessage::GetType::s_guard & 1)) {
        SelectPartyMemberIndexMessage::GetType::s_guard |= 1;
        if (!(DAT_00C1D264 & 1)) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberIndexMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectPartyMemberIndexMessage::s_classInfo, (unsigned int)h);
}
