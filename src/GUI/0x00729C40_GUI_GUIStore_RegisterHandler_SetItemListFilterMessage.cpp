#include "GUI/GUIStore.h"
#include "SetItemListFilterMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetItemListFilterMessage,
    &GUI::GUIStore::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::SetItemListFilterMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIStore::HandleMessage_SetItemListFilterMessage;
}

// FUNCTION: 0x00729C40
void GUI::GUIStore::RegisterHandler_SetItemListFilterMessage()
{
    Handler* h = new Handler;
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0) {
        SetItemListFilterMessage::GetType::s_guard |= 1;
        SetItemListFilterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SetItemListFilterMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
