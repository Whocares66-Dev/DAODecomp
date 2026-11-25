// Candidate for 0x00512840 GUI::ScaleformManager::RegisterHandler_GUICursorScrollUpMessage.

#include "MessageRegistry.h"
#include "GUICursorScrollUpMessage.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
// Keep this source's receiver layout alongside the template's overload list.
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

extern int DAT_00C3138C;
extern int DAT_00C1D264;

// FUNCTION: 0x00512840
void GUI::ScaleformManager::RegisterHandler_GUICursorScrollUpMessage() {
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorScrollUpMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
        GUICursorScrollUpMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage> Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C3138C & 1) == 0) {
        DAT_00C3138C |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorScrollUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&GUICursorScrollUpMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
