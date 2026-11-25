// Candidate for 0x005130F0 GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonUpMessage
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUICursorRightButtonUpMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

#include "MessageRegistry.h"

// This entry point supplements the minimal receiver declaration in the shared header.

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
    GUICursorRightButtonUpMessage,
    &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorRightButtonUpMessage&);
        bool (__thiscall *address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage;
    scaleformHandlerFn = fn.address;
}

// FUNCTION: 0x005130F0
void GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonUpMessage() {
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorRightButtonUpMessage::GetType::s_guard & 1) == 0) {
        GUICursorRightButtonUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&GUICursorRightButtonUpMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
