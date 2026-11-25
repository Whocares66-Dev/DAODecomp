#include "GUI/DragonAgeGUISystem.h"
#include "GUI/ShowContainerGUIMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowContainerGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowContainerGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage;
}

extern unsigned DAT_00c33358;
extern unsigned DAT_00C1D264;

// FUNCTION: 0x0060D340
void GUI::DragonAgeGUISystem::RegisterHandler_ShowContainerGUIMessage()
{
    Handler* h = new Handler;
    if ((DAT_00c33358 & 1) == 0) {
        DAT_00c33358 |= 1;
        GUI::ShowContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::ShowContainerGUIMessage::s_classInfo, (unsigned int)h);
}
