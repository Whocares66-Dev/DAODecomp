#include <vector>
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "GUI/GoToGuiWithFollowerMessage.h"
#include "MessageRegistry.h"
// Import the callback declarations while retaining this receiver's layout.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"
namespace GUI {
struct ClassNode { int unk0; void* parent; };

}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToGuiWithFollowerMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::GoToGuiWithFollowerMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage;
}

// FUNCTION: 0x0060D7C0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToGuiWithFollowerMessage()
{
    Handler* h = new Handler;
    if ((GUI::GoToGuiWithFollowerMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToGuiWithFollowerMessage::GetType::s_guard |= 1;
        GUI::GoToGuiWithFollowerMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::GoToGuiWithFollowerMessage::s_classInfo, (unsigned int)h);
}
