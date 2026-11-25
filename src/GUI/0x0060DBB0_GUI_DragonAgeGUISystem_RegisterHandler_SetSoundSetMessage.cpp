// Candidate for 0x0060DBB0 GUI::DragonAgeGUISystem::RegisterHandler_SetSoundSetMessage.
#include "SetSoundSetMessage.h"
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
    SetSoundSetMessage, &GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SetSoundSetMessage&)>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage;
}

// FUNCTION: 0x0060DBB0
void GUI::DragonAgeGUISystem::RegisterHandler_SetSoundSetMessage()
{
    Handler* h = new Handler;
    if ((SetSoundSetMessage::GetType::s_guard & 1) == 0) {
        SetSoundSetMessage::GetType::s_guard = SetSoundSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SetSoundSetMessage::s_classInfo, (unsigned int)h);
}
