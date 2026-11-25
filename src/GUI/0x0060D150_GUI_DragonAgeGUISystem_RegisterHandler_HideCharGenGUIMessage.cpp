// Candidate for 0x0060D150 GUI::DragonAgeGUISystem::RegisterHandler_HideCharGenGUIMessage.

#include "Messages/Private/MessageHandler.h"
#include "GUI/HideCharGenGUIMessage.h"
#include "MessageRegistry.h"
// The shared header supplies callback declarations, not registration members.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "GUI/GUISystem.h"

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::HideCharGenGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::HideCharGenGUIMessage&))&handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage;
}
}}

#include "IGUISystem.h"

extern int DAT_00c33334;

// FUNCTION: 0x0060D150
void GUI::DragonAgeGUISystem::RegisterHandler_HideCharGenGUIMessage() {
    Handler* h = new Handler();
    if ((DAT_00c33334 & 1) == 0) {
        DAT_00c33334 |= 1;
        GUI::HideCharGenGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::HideCharGenGUIMessage::s_classInfo, (unsigned int)h);
}
