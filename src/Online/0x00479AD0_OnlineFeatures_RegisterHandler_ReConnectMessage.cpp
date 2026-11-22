// Candidate for 0x00479AD0 OnlineFeatures::RegisterHandler_ReConnectMessage.
#include "ReConnectMessage.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

class OFBase1 {
public:
    virtual void vf00();
};
class OFBase2 {
public:
    virtual void vf00();
};
namespace Registration {
class OnlineFeatures : public OFBase1, public OFBase2 {
public:
    static void* StaticClassInfo();
    bool HandleMessage(const ReConnectMessage& message);
    void RegisterHandler_ReConnectMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
__forceinline void* operator new(unsigned int, void* p) { return p; }
void* __cdecl operator_new(unsigned int size);
typedef Messages::Private::MemberFunctionMessageHandler<::OnlineFeatures, ReConnectMessage,
    &::OnlineFeatures::HandleMessage> ReConnectHandler;
inline ReConnectHandler* ConstructHandler(void* storage, bool (Registration::OnlineFeatures::*fn)(const ReConnectMessage&))
{
    ReConnectHandler* h = new (storage) ReConnectHandler();
    typedef bool (Registration::OnlineFeatures::*Callback)(const ReConnectMessage&);
    *reinterpret_cast<Callback*>(&h->handlerFn) = fn;
    return h;
}

// FUNCTION: 0x00479AD0
void Registration::OnlineFeatures::RegisterHandler_ReConnectMessage()
{
    ReConnectHandler* handler = (ReConnectHandler*)operator_new(0x10);
    if (handler) {
        handler = ConstructHandler(handler, &Registration::OnlineFeatures::HandleMessage);
    } else {
        handler = 0;
    }
    if ((ReConnectMessage::GetType::s_guard & 1) == 0) {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        ReConnectMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ReConnectMessage::s_classInfo, (unsigned int)handler);
}

