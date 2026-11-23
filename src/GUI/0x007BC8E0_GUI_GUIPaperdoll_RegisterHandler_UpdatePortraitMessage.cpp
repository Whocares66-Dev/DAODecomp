#include "Messages/MessageReceiver.h"
#include "UpdatePortraitMessage.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#define GUIPaperdoll GUIPaperdollCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPaperdoll

namespace SmartData {
struct MIBaseA { virtual void BaseA(); };
struct MIBaseB { virtual void BaseB(); };
class SmartObject : public MIBaseA, public MIBaseB {
public:
    char pad0[0x1c - 8];
};
}

namespace GUI {
class GUIPaperdoll : public SmartData::SmartObject, public GUIPaperdollCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    bool HandleMessage_UpdatePortraitMessage(const UpdatePortraitMessage& message);
    void RegisterHandler_UpdatePortraitMessage();
};
}

Messages::ClassInfo UpdatePortraitMessage::s_classInfo;
Messages::ClassInfo GUI::GUIPaperdoll::s_classInfo;
unsigned DAT_00C331BC;
unsigned GUI::GUIPaperdoll::GetClassInfo::s_guard;
Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo Messages::MessageReceiver::s_classInfo;
inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll,
    UpdatePortraitMessage, &GUI::GUIPaperdoll::HandleMessage_UpdatePortraitMessage> PortraitHandler;
__forceinline PortraitHandler* ConstructHandler(PortraitHandler* h,
    bool (GUI::GUIPaperdoll::*callback)(const UpdatePortraitMessage&))
{
    h->PortraitHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::GUIPaperdoll::**)(const UpdatePortraitMessage&)>(&h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x007BC8E0
void GUI::GUIPaperdoll::RegisterHandler_UpdatePortraitMessage()
{
    PortraitHandler* h = static_cast<PortraitHandler*>(operator_new(0x10));
    if (h) {
        h = ConstructHandler(h, &GUIPaperdoll::HandleMessage_UpdatePortraitMessage);
    } else {
        h = 0;
    }
    if ((DAT_00C331BC & 1) == 0) {
        DAT_00C331BC |= 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIPaperdoll::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIPaperdoll::GetClassInfo::s_guard |= 1;
        GUI::GUIPaperdoll::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUI::GUIPaperdoll::s_classInfo), reinterpret_cast<unsigned int*>(&UpdatePortraitMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

