#include "GUI/GUIInventory.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, ClearNewlyAcquiredFlagMessage,
    &GUI::GUIInventory::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const ::ClearNewlyAcquiredFlagMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage;
}

// FUNCTION: 0x007320B0
void GUI::GUIInventory::RegisterHandler_ClearNewlyAcquiredFlagMessage()
{
    Handler* h = new Handler;
    if ((ClearNewlyAcquiredFlagMessage::GetType::s_guard & 1) == 0) {
        ClearNewlyAcquiredFlagMessage::GetType::s_guard |= 1;
        ClearNewlyAcquiredFlagMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ClearNewlyAcquiredFlagMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
