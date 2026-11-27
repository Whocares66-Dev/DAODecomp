#include "GUI/GUICrafting.h"
#include "CountIngredientsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICrafting, CountIngredientsMessage,
    &GUI::GUICrafting::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICrafting::*Callback)(const ::CountIngredientsMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICrafting::HandleMessage_CountIngredientsMessage;
}

// FUNCTION: 0x00726560
void GUI::GUICrafting::RegisterHandler_CountIngredientsMessage()
{
    Handler* h = new Handler;
    if ((CountIngredientsMessage::GetType::s_guard & 1) == 0) {
        CountIngredientsMessage::GetType::s_guard |= 1;
        CountIngredientsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&CountIngredientsMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
