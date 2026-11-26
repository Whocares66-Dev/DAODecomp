#include "GUI/GUICrafting.h"
#include "CraftItemMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICrafting, CraftItemMessage,
    &GUI::GUICrafting::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICrafting::*Callback)(const ::CraftItemMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICrafting::HandleMessage_CraftItemMessage;
}

// FUNCTION: 0x007265E0
void GUI::GUICrafting::RegisterHandler_CraftItemMessage()
{
    Handler* h = new Handler;
    if ((CraftItemMessage::GetType::s_guard & 1) == 0) {
        CraftItemMessage::GetType::s_guard |= 1;
        CraftItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&CraftItemMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
