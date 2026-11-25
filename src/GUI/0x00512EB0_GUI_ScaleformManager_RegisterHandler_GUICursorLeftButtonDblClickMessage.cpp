// Candidate for 0x00512EB0 GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDblClickMessage.

#include "MessageRegistry.h"
#include "GUICursorLeftButtonDblClickMessage.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
// Keep this source's receiver layout alongside the template's overload list.
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

extern int DAT_00c31370;
extern int DAT_00c1d264;

// FUNCTION: 0x00512EB0
void GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDblClickMessage() {
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorLeftButtonDblClickMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
        GUICursorLeftButtonDblClickMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage> Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00c31370 & 1) == 0) {
        DAT_00c31370 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&GUICursorLeftButtonDblClickMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
