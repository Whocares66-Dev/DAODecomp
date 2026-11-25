// The observer and registry headers describe different legacy vector interfaces.
#include "Messages/Observer.h"
#include "MessageRegistry.h"
#include "ShowCraftingGUIMessage.h"
// The handler header supplies callback interfaces rather than receiver layouts.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

extern unsigned int DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}

#include "IGUISystem.h"

template<> inline Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    ShowCraftingGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const ShowCraftingGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage;
}

// FUNCTION: 0x0060D1E0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCraftingGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
        ShowCraftingGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage> Handler;
    Handler* h = new Handler;
    if ((ShowCraftingGUIMessage::GetType::s_guard & 1) == 0) {
        ShowCraftingGUIMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
                                       (unsigned int*)&ShowCraftingGUIMessage::s_classInfo, (unsigned int)h);
}
