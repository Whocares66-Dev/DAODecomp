#include "GUI/GUICharGen.h"
#include "UpdateHeroAppearanceMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, UpdateHeroAppearanceMessage,
    &GUI::GUICharGen::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int* msg);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage;
}

// FUNCTION: 0x00738970
void GUI::GUICharGen::RegisterHandler_UpdateHeroAppearanceMessage()
{
    Handler* h = new Handler;
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0) {
        UpdateHeroAppearanceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UpdateHeroAppearanceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&UpdateHeroAppearanceMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
