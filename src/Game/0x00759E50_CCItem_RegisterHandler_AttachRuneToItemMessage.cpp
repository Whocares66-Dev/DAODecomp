#include "MessageRegistry.h"
#include "AttachRuneToItemMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "CCItem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCItem : public ::CCItem {
public:
    static void* StaticClassInfo();
    bool HandleMessage_AttachRuneToItemMessage(const AttachRuneToItemMessage& message);
    void RegisterHandler_AttachRuneToItemMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
extern unsigned int DAT_00C1D264;

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, AttachRuneToItemMessage,
    &CCItem::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCItem::*Callback)(const AttachRuneToItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCItem::HandleMessage_AttachRuneToItemMessage;
}

// FUNCTION: 0x00759E50
void Registration::CCItem::RegisterHandler_AttachRuneToItemMessage()
{
    Handler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        h = new (mem) Handler;
    } else {
        h = 0;
    }
    if (!(AttachRuneToItemMessage::GetType::s_guard & 1)) {
        AttachRuneToItemMessage::GetType::s_guard |= 1;
        if (!(DAT_00C1D264 & 1)) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AttachRuneToItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&AttachRuneToItemMessage::s_classInfo, (unsigned int)h);
}
