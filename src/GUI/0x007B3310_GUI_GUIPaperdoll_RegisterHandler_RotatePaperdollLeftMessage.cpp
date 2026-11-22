#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"
#include "RotatePaperdollLeftMessage.h"
// The callback catalog also declares receivers whose layouts are local here.
#define GUIPaperdoll GUIPaperdollCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPaperdoll
// These independent registry declarations conflict with the observer containers.
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std

struct ClassNode {
    int unk0;
    void* parent;
};
namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void OnNotifierDestroyed();
};
}
namespace GUI {
class GUIPaperdoll : public SmartData::SmartObject {
public:
    bool HandleMessage_RotatePaperdollLeftMessage(const RotatePaperdollLeftMessage& msg);
    void RegisterHandler_RotatePaperdollLeftMessage();
    static ClassNode s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
}

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo RotatePaperdollLeftMessage::s_classInfo;
unsigned RotatePaperdollLeftMessage::GetType::s_guard;
ClassNode GUI::GUIPaperdoll::s_classInfo;
unsigned GUI::GUIPaperdoll::GetClassInfo::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll,
    RotatePaperdollLeftMessage, &GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage> PaperdollHandler;
template<> inline PaperdollHandler::MemberFunctionMessageHandler() {}
__forceinline PaperdollHandler* ConstructHandler(PaperdollHandler* h,
    bool (GUI::GUIPaperdoll::*callback)(const RotatePaperdollLeftMessage&)) {
    h->PaperdollHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::GUIPaperdoll::**)(const RotatePaperdollLeftMessage&)>(&h->handlerFn) = callback;
    return h;
}
void* operator_new(unsigned int size);

// FUNCTION: 0x007B3310
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollLeftMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll,
        RotatePaperdollLeftMessage, &GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage> Handler;
    void* memory = operator_new(sizeof(Handler));
    Handler* h;
    if (memory) {
        h = ConstructHandler(static_cast<Handler*>(memory), &GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage);
    } else {
        h = 0;
    }
    if ((RotatePaperdollLeftMessage::GetType::s_guard & 1) == 0) {
        RotatePaperdollLeftMessage::GetType::s_guard = RotatePaperdollLeftMessage::GetType::s_guard | 1;
        RotatePaperdollLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIPaperdoll::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIPaperdoll::GetClassInfo::s_guard = GUI::GUIPaperdoll::GetClassInfo::s_guard | 1;
        GUI::GUIPaperdoll::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUI::GUIPaperdoll::s_classInfo), reinterpret_cast<unsigned int*>(&RotatePaperdollLeftMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}


