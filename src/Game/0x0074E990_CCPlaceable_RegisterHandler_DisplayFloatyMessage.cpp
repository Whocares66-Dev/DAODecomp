#include <windows.h>
#include "DisplayFloatyMessage.h"  // verified class header (tools/adopt.py)
#include "MessageRegistry.h"
// This header declares a minimal receiver; retain the local complete layout.
#include "CCPlaceable.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

class CCObjectBase {
public:
    virtual void vf00();
};
class ItemPossessorBase {
public:
    virtual void vf00();
};

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, DisplayFloatyMessage, &CCPlaceable::HandleMessage_DisplayFloatyMessage> DisplayFloatyHandler;

// FUNCTION: 0x0074E990
void CCPlaceable::RegisterHandler_DisplayFloatyMessage()
{
    DisplayFloatyHandler* h = (DisplayFloatyHandler*)::operator new(0x10);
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
