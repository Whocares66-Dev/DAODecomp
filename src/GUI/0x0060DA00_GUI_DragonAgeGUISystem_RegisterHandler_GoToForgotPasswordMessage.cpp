// Candidate for 0x0060DA00 GUI::DragonAgeGUISystem::RegisterHandler_GoToForgotPasswordMessage.
#include "GUI/GoToForgotPasswordMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "MessageRegistry.h"
// The shared receiver declarations supply callbacks, not registration members.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace GUI {
class StubBaseB { public: int unkB; };

}
#include "IGUISystem.h"
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToForgotPasswordMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToForgotPasswordMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToForgotPasswordMessage&)>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToForgotPasswordMessage;
}

// FUNCTION: 0x0060DA00
void GUI::DragonAgeGUISystem::RegisterHandler_GoToForgotPasswordMessage()
{
    Handler* h = new Handler;
    if ((GoToForgotPasswordMessage::GetType::s_guard & 1) == 0) {
        GoToForgotPasswordMessage::GetType::s_guard = GoToForgotPasswordMessage::GetType::s_guard | 1;
        GoToForgotPasswordMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GoToForgotPasswordMessage::s_classInfo, (unsigned int)h);
}
