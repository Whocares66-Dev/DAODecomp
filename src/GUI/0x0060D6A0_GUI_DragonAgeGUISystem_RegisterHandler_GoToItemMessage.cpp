#include "Messages/Private/MessageHandler.h"
#include "GUI/GoToItemMessage.h"
#include "MessageRegistry.h"
// Import callback declarations while retaining the registration receiver layout.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GetClassInfo

#include "IGUISystem.h"

namespace GUI {

unsigned int GoToItemMessage::GetType::s_guard;
Messages::ClassInfo GoToItemMessage::s_classInfo;
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToItemMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToItemMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToItemMessage;
}

// FUNCTION: 0x0060D6A0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToItemMessage()
{
    Handler* h = new Handler();
    if ((GUI::GoToItemMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToItemMessage::GetType::s_guard = GUI::GoToItemMessage::GetType::s_guard | 1;
        GUI::GoToItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::GoToItemMessage::s_classInfo, (unsigned int)h);
}
