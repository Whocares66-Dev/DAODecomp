#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/UpdateFloatyLayerStageSizeMessage.h"

#include "MessageRegistry.h"

#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::UpdateFloatyLayerStageSizeMessage, &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage> Handler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::UpdateFloatyLayerStageSizeMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage;
}
}}


// FUNCTION: 0x0060D460
void GUI::DragonAgeGUISystem::RegisterHandler_UpdateFloatyLayerStageSizeMessage()
{
    Handler* h = new Handler;

    if ((UpdateFloatyLayerStageSizeMessage::GetType::s_guard & 1) == 0) {
        UpdateFloatyLayerStageSizeMessage::GetType::s_guard |= 1;
        UpdateFloatyLayerStageSizeMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&UpdateFloatyLayerStageSizeMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
