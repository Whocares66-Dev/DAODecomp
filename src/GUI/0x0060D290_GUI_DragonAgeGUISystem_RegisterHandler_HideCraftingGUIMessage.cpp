#include "HideCraftingGUIMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "MessageRegistry.h"

// The shared receiver declarations expose the callback overloads.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "GUI/GUISystem.h"

typedef GUI::DragonAgeGUISystem Receiver;
typedef bool (Receiver::*Callback)(const HideCraftingGUIMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver, HideCraftingGUIMessage,
    &Receiver::HandleMessage_HideCraftingGUIMessage> Handler;

inline Messages::Private::MessageHandler::MessageHandler() {}
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<Callback*>(&handlerFn) = &Receiver::HandleMessage_HideCraftingGUIMessage;
}
#include "IGUISystem.h"

extern int DAT_00c331e0;
extern int DAT_00c1d264;

// FUNCTION: 0x0060D290
void GUI::DragonAgeGUISystem::RegisterHandler_HideCraftingGUIMessage()
{
    Handler* h = new Handler();
    if ((DAT_00c331e0 & 1) == 0) {
        DAT_00c331e0 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&HideCraftingGUIMessage::s_classInfo, (unsigned int)h);
}
