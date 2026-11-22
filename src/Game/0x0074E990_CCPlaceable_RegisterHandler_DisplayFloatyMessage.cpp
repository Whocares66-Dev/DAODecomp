#include <windows.h>
#include "DisplayFloatyMessage.h"  // verified class header (tools/adopt.py)
// The legacy registry's Messages facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// This header declares a minimal receiver; retain the local complete layout.
#define CCPlaceable CCPlaceableMessageReceiver
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCPlaceable

inline Messages::Private::MessageHandler::MessageHandler() {}

void* __cdecl operator_new(unsigned int size);

class CCObjectBase {
public:
    virtual void vf00();
};
class ItemPossessorBase {
public:
    virtual void vf00();
};

class CCPlaceable : public CCObjectBase, public ItemPossessorBase {
public:
    int pad0[0x6F0 / 4];
    static void* StaticClassInfo();
    bool HandleMessage_DisplayFloatyMessage(const DisplayFloatyMessage& msg);
    void RegisterHandler_DisplayFloatyMessage();
};

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, DisplayFloatyMessage, &CCPlaceable::HandleMessage_DisplayFloatyMessage> DisplayFloatyHandler;

// FUNCTION: 0x0074E990
void CCPlaceable::RegisterHandler_DisplayFloatyMessage()
{
    DisplayFloatyHandler* h = (DisplayFloatyHandler*)operator_new(0x10);
    if (h != 0) {
        h->DisplayFloatyHandler::MemberFunctionMessageHandler();
        // Store the receiver's two-word member pointer in the handler payload.
        typedef bool (CCPlaceable::*Handler)(const DisplayFloatyMessage&);
        *(Handler*)&h->handlerFn = &CCPlaceable::HandleMessage_DisplayFloatyMessage;
    } else {
        h = 0;
    }
    if ((DisplayFloatyMessage::GetType::s_guard & 1) == 0) {
        DisplayFloatyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayFloatyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)CCPlaceable::StaticClassInfo(), (unsigned int*)&DisplayFloatyMessage::s_classInfo, (unsigned int)h);
}
