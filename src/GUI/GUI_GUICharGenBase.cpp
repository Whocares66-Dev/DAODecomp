#include "GUI/GUIScene.h"
#include "GUI/GUICharGenBase.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "AutoLevelUpMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, AutoLevelUpMessage,
    &GUI::GUICharGenBase::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const ::AutoLevelUpMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage_AutoLevelUpMessage;
}

// From src/GUI/0x007FD2E0_GUI_GUICharGenBase_RegisterMessageHandlers.cpp
// FUNCTION: 0x007FD2E0
void GUI::GUICharGenBase::RegisterMessageHandlers()
{
    static unsigned char s_registered;
    if (s_registered != 0) {
        return;
    }
    s_registered = 1;
    GUICharGenBase* self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_ResetMessage();
    self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_CharGenEndMessage();
    self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_AutoLevelUpMessage();
}

// From src/GUI/0x007FD250_GUI_GUICharGenBase_RegisterHandler_AutoLevelUpMessage.cpp
// FUNCTION: 0x007FD250
void GUI::GUICharGenBase::RegisterHandler_AutoLevelUpMessage()
{
    Handler* h = new Handler;
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0) {
        AutoLevelUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AutoLevelUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&AutoLevelUpMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
