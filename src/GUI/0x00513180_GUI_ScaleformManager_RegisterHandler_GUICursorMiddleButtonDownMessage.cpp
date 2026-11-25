// Candidate for 0x00513180 GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDownMessage.

#include "MessageRegistry.h"
#include "GUICursorMiddleButtonDownMessage.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
// Keep this source's receiver layout alongside the template's overload list.
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

extern int DAT_00C31374;
extern int DAT_00C1D264;

// FUNCTION: 0x00513180
void GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDownMessage() {
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorMiddleButtonDownMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
        GUICursorMiddleButtonDownMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage> Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31374 & 1) == 0) {
        DAT_00C31374 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&GUICursorMiddleButtonDownMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
