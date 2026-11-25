#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/ShowInventoryGUIMessage.h"

#include "MessageRegistry.h"

#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ShowInventoryGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowInventoryGUIMessage> Handler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowInventoryGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowInventoryGUIMessage;
}
}}

extern unsigned DAT_00c33238;

// FUNCTION: 0x0060CE80
void GUI::DragonAgeGUISystem::RegisterHandler_ShowInventoryGUIMessage()
{
    Handler* h = new Handler;

    if ((DAT_00c33238 & 1) == 0) {
        DAT_00c33238 |= 1;
        ShowInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&ShowInventoryGUIMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
