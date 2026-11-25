// Candidate for 0x00513060 GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDblClickMessage.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
#include "MessageRegistry.h"
#include "GUICursorRightButtonDblClickMessage.h"  // verified class header (tools/adopt.py)

extern int DAT_00c31388;
extern int DAT_00c1d264;
extern int DAT_00c3139c;

extern Messages::ClassInfo DAT_00BF64EC; // GUI::ScaleformManager::s_classInfo
inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x00513060
void __fastcall RegisterHandler_GUICursorRightButtonDblClickMessage(MessageRegistry* registry) {
    typedef Messages::Private::MemberFunctionMessageHandler<
        GUI::ScaleformManager, GUICursorRightButtonDblClickMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage> Handler;
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorRightButtonDblClickMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *(bool (__thiscall **)(void*, void*))&fp;
    } else {
        h = 0;
    }
    if ((DAT_00c31388 & 1) == 0) {
        DAT_00c31388 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c3139c & 1) == 0) {
        DAT_00c3139c |= 1;
        DAT_00BF64EC.parent = (Messages::ClassInfo*)&Messages::MessageReceiver::s_classInfo;
    }
    registry->Register((unsigned int*)&DAT_00BF64EC, (unsigned int*)&GUICursorRightButtonDblClickMessage::s_classInfo, (unsigned int)h);
}
