// Candidate for 0x005132A0 GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonUpMessage.

#include "MessageRegistry.h"
#include "GUICursorMiddleButtonUpMessage.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
// Keep this source's receiver layout alongside the template's overload list.
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

extern int DAT_00C31378;
extern int DAT_00C1D264;

// FUNCTION: 0x005132A0
void GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonUpMessage() {
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorMiddleButtonUpMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
        GUICursorMiddleButtonUpMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage> Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31378 & 1) == 0) {
        DAT_00C31378 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&GUICursorMiddleButtonUpMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
