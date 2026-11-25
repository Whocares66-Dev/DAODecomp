// Candidate for 0x00512F40 GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonUpMessage
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUICursorLeftButtonUpMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

#include "MessageRegistry.h"

// This entry point supplements the minimal receiver declaration in the shared header.

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
    GUICursorLeftButtonUpMessage,
    &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorLeftButtonUpMessage&);
        bool (__thiscall *address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage;
    scaleformHandlerFn = fn.address;
}

extern int DAT_00C1D264;

// FUNCTION: 0x00512F40
void GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonUpMessage() {
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorLeftButtonUpMessage::GetType::s_guard & 1) == 0) {
        GUICursorLeftButtonUpMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&GUICursorLeftButtonUpMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
