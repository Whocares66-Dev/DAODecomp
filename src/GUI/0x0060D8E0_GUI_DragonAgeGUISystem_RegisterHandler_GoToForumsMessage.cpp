// Candidate for 0x0060D8E0 GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage.
#include "GUI/GoToForumsMessage.h"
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
    GUI::GoToForumsMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToForumsMessage&)>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage;
}

// FUNCTION: 0x0060D8E0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage()
{
    Handler* h = new Handler;
    if ((GoToForumsMessage::GetType::s_guard & 1) == 0) {
        GoToForumsMessage::GetType::s_guard = GoToForumsMessage::GetType::s_guard | 1;
        GoToForumsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GoToForumsMessage::s_classInfo, (unsigned int)h);
}
