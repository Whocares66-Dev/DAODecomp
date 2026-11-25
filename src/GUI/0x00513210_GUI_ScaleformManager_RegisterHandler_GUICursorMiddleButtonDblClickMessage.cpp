#include "MessageRegistry.h"
// Candidate for 0x00513210 GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDblClickMessage
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUICursorMiddleButtonDblClickMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

// This entry point supplements the minimal receiver declaration in the shared header.

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
    GUICursorMiddleButtonDblClickMessage,
    &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorMiddleButtonDblClickMessage&);
        bool (__thiscall *address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage;
    scaleformHandlerFn = fn.address;
}

// FUNCTION: 0x00513210
void GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDblClickMessage() {
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorMiddleButtonDblClickMessage::GetType::s_guard & 1) == 0) {
        GUICursorMiddleButtonDblClickMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUICursorMiddleButtonDblClickMessage::s_classInfo, (unsigned int)h);
}
