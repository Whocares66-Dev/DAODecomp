#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "EquipmentChangedMessage.h"
// Isolate the registry's unrelated legacy sender and vector declarations.
#define Messages RegistryMessageSender
#define vector RegistryVector
#define std RegistryContainers
#include "MessageRegistry.h"
#undef std
#undef vector
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The specialization catalog supplies callback signatures, not the receiver layout.
#define GUIPaperdoll GUIPaperdollCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPaperdoll

namespace GUI {
class __multiple_inheritance GUIPaperdoll : public Messages::MessageReceiver, public Messages::Observer {
public:
    char pad0[0x204];
    void RegisterHandler_EquipmentChangedMessage();
    bool HandleMessage_EquipmentChangedMessage(const EquipmentChangedMessage& msg);
    static Messages::ClassInfo s_classInfo;
    __forceinline Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
        }
        return reinterpret_cast<Messages::ClassInfo*>(&s_classInfo);
    }
};
Messages::ClassInfo GUIPaperdoll::s_classInfo;
}
Messages::ClassInfo EquipmentChangedMessage::s_classInfo;
unsigned int EquipmentChangedMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

// FUNCTION: 0x007BAF70
void GUI::GUIPaperdoll::RegisterHandler_EquipmentChangedMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll, EquipmentChangedMessage, &GUIPaperdoll::HandleMessage_EquipmentChangedMessage> Handler;
    Handler* h = static_cast<Handler*>(operator_new(0x10));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        *reinterpret_cast<bool (GUIPaperdoll::**)(const EquipmentChangedMessage&)>(&h->handlerFn) = &GUIPaperdoll::HandleMessage_EquipmentChangedMessage;
    } else {
        h = 0;
    }
    if ((EquipmentChangedMessage::GetType::s_guard & 1) == 0) {
        EquipmentChangedMessage::GetType::s_guard |= 1;
        EquipmentChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUIPaperdoll::GetClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&GUI::GUIPaperdoll::s_classInfo),
        reinterpret_cast<unsigned int*>(&EquipmentChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}


