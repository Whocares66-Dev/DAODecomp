#include "CItem.h"  // verified class header (tools/adopt.py)
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "AttachRuneToItemMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

class CCObject {
public:
    int pad0[0x10 / 4];
};

namespace Registration {
class CCItem : public CCObject, public CItem {
public:
    static void* StaticClassInfo();
    bool HandleMessage_AttachRuneToItemMessage(void* message);
    void RegisterHandler_AttachRuneToItemMessage();
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }
inline Messages::Private::MessageHandler::MessageHandler() {}
extern unsigned int DAT_00C1D264;

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, AttachRuneToItemMessage,
    &CCItem::HandleMessage> AttachHandler;

template<> inline AttachHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCItem::*Callback)(void*);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCItem::HandleMessage_AttachRuneToItemMessage;
}

// FUNCTION: 0x00759E50
void Registration::CCItem::RegisterHandler_AttachRuneToItemMessage()
{
    AttachHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) AttachHandler;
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
