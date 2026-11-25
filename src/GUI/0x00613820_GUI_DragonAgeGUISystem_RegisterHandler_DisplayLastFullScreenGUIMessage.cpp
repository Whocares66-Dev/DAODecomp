#include "GUI/DragonAgeGUISystem.h"
#include "DisplayLastFullScreenGUIMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayLastFullScreenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const DisplayLastFullScreenGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage;
}

extern unsigned DAT_00C331C8;
extern unsigned DAT_00C1D264;

// FUNCTION: 0x00613820
void GUI::DragonAgeGUISystem::RegisterHandler_DisplayLastFullScreenGUIMessage()
{
    Handler* h = new Handler;
    if ((DAT_00C331C8 & 1) == 0) {
        DAT_00C331C8 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayLastFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&DisplayLastFullScreenGUIMessage::s_classInfo, (unsigned int)h);
}
