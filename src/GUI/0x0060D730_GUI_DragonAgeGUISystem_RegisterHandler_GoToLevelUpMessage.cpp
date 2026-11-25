#include "Messages/Private/MessageHandler.h"
#include "GUI/GoToLevelUpMessage.h"
#include "MessageRegistry.h"
// Import callback declarations while retaining the registration receiver layout.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"

namespace GUI {

unsigned int GoToLevelUpMessage::GetType::s_guard;
Messages::ClassInfo GoToLevelUpMessage::s_classInfo;
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToLevelUpMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToLevelUpMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage;
}

// FUNCTION: 0x0060D730
void GUI::DragonAgeGUISystem::RegisterHandler_GoToLevelUpMessage()
{
    Handler* h = new Handler();
    if ((GUI::GoToLevelUpMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToLevelUpMessage::GetType::s_guard = GUI::GoToLevelUpMessage::GetType::s_guard | 1;
        GUI::GoToLevelUpMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::GoToLevelUpMessage::s_classInfo, (unsigned int)h);
}
