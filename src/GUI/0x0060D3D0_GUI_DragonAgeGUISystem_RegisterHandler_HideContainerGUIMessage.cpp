#include "GUI/HideContainerGUIMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "MessageRegistry.h"

#include "IGUISystem.h"

#include "GUI/GUISystem.h"

typedef GUI::DragonAgeGUISystem Receiver;
typedef bool (Receiver::*ContainerCallback)(const GUI::HideContainerGUIMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver,
    GUI::HideContainerGUIMessage, &Receiver::HandleMessage_HideContainerGUIMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<ContainerCallback*>(&handlerFn) = &Receiver::HandleMessage_HideContainerGUIMessage;
}
}}


// FUNCTION: 0x0060D3D0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContainerGUIMessage()
{
    Handler* h = new Handler;
    if ((HideContainerGUIMessage::GetType::s_guard & 1) == 0) {
        HideContainerGUIMessage::GetType::s_guard |= 1;
        HideContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&HideContainerGUIMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
