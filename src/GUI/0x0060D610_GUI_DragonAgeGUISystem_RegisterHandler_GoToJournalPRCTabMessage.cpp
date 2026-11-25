#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// Candidate for 0x0060D610 GUI::DragonAgeGUISystem::RegisterHandler_GoToJournalPRCTabMessage.

#include "Messages/Private/MessageHandler.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "MessageRegistry.h"
// The shared header supplies callback declarations, not registration members.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "GUI/GUISystem.h"

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToJournalPRCTabMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToJournalPRCTabMessage&))&handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage;
}
}}

#include "IGUISystem.h"

extern int DAT_00c3340c;

// FUNCTION: 0x0060D610
void GUI::DragonAgeGUISystem::RegisterHandler_GoToJournalPRCTabMessage() {
    Handler* h = new Handler();
    if ((DAT_00c3340c & 1) == 0) {
        DAT_00c3340c |= 1;
        GUI::GoToJournalPRCTabMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::GoToJournalPRCTabMessage::s_classInfo, (unsigned int)h);
}

