#include "ItemPossessor.h"
#include "InventoryClosedMessage.h"
// The callback catalog doesn't describe CCPlaceable's multiple inheritance.
#define CCPlaceable CCPlaceableCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCPlaceable

class CCObject {};
class CCPlaceable : public CCObject, public ItemPossessor {
public:
    static void* StaticClassInfo();
    bool HandleMessage_InventoryClosedMessage(const InventoryClosedMessage& message);
    void RegisterHandler_InventoryClosedMessage();
};
namespace Messages {
class MessageRegistry {
public:
    void Register(void* staticInfo, void* classInfo, void* handler);
};
}
extern unsigned int DAT_00C1D264; // GameMessage type guard
void* operator_new(unsigned int size);

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, InventoryClosedMessage,
    &CCPlaceable::HandleMessage_InventoryClosedMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (CCPlaceable::*Callback)(const InventoryClosedMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCPlaceable::HandleMessage_InventoryClosedMessage;
}

// FUNCTION: 0x0074EA10
void CCPlaceable::RegisterHandler_InventoryClosedMessage()
{
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
    } else {
        h = 0;
    }
    if ((InventoryClosedMessage::GetType::s_guard & 1) == 0) {
        InventoryClosedMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        InventoryClosedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(StaticClassInfo(), &InventoryClosedMessage::s_classInfo, h);
}
