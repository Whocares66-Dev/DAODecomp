#include "GUI/DragonAgeGUISystem.h"
#include "GUI/ShowCharGenGUIMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowCharGenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowCharGenGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage;
}

// FUNCTION: 0x0060D0C0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCharGenGUIMessage()
{
    Handler* h = new Handler;
    if ((GUI::ShowCharGenGUIMessage::GetType::s_guard & 1) == 0) {
        GUI::ShowCharGenGUIMessage::GetType::s_guard |= 1;
        GUI::ShowCharGenGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::ShowCharGenGUIMessage::s_classInfo, (unsigned int)h);
}
