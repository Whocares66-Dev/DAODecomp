#include "MessageRegistry.h"
// Candidate for 0x00512FD0 GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUICursorRightButtonDownMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

// This entry point supplements the minimal receiver declaration in the shared header.

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
    GUICursorRightButtonDownMessage,
    &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorRightButtonDownMessage&);
        bool (__thiscall *address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage;
    scaleformHandlerFn = fn.address;
}

extern unsigned int DAT_00C1D264;

// FUNCTION: 0x00512FD0
void GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage() {
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorRightButtonDownMessage::GetType::s_guard & 1) == 0) {
        GUICursorRightButtonDownMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUICursorRightButtonDownMessage::s_classInfo, (unsigned int)h);
}
