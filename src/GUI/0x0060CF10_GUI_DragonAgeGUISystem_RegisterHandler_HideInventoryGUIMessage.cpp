#include "GUI/DragonAgeGUISystem.h"
#include "GUI/HideInventoryGUIMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideInventoryGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::HideInventoryGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage;
}

// FUNCTION: 0x0060CF10
void GUI::DragonAgeGUISystem::RegisterHandler_HideInventoryGUIMessage()
{
    Handler* h = new Handler;
    if ((GUI::HideInventoryGUIMessage::GetType::s_guard & 1) == 0) {
        GUI::HideInventoryGUIMessage::GetType::s_guard |= 1;
        GUI::HideInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::HideInventoryGUIMessage::s_classInfo, (unsigned int)h);
}
