#include "GUI/DragonAgeGUISystem.h"
#include "CycleFullScreenGUILeftMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, CycleFullScreenGUILeftMessage, &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const CycleFullScreenGUILeftMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage;
}

// FUNCTION: 0x00613980
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUILeftMessage()
{
    Handler* h = new Handler;
    if ((CycleFullScreenGUILeftMessage::GetType::s_guard & 1) == 0) {
        CycleFullScreenGUILeftMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CycleFullScreenGUILeftMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&CycleFullScreenGUILeftMessage::s_classInfo, (unsigned int)h);
}
