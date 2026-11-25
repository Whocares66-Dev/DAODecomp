#include "GUI/DragonAgeGUISystem.h"
#include "GUI/UpdateFloatyLayerStageSizeMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::UpdateFloatyLayerStageSizeMessage, &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::UpdateFloatyLayerStageSizeMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage;
}

// FUNCTION: 0x0060D460
void GUI::DragonAgeGUISystem::RegisterHandler_UpdateFloatyLayerStageSizeMessage()
{
    Handler* h = new Handler;
    if ((GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard & 1) == 0) {
        GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard |= 1;
        GUI::UpdateFloatyLayerStageSizeMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::UpdateFloatyLayerStageSizeMessage::s_classInfo, (unsigned int)h);
}
