#include "GUI/DragonAgeGUISystem.h"
#include "GUI/TestSoundSetMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::TestSoundSetMessage, &GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::TestSoundSetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage;
}

// FUNCTION: 0x0060DC60
void GUI::DragonAgeGUISystem::RegisterHandler_TestSoundSetMessage()
{
    Handler* h = new Handler;
    if ((GUI::TestSoundSetMessage::GetType::s_guard & 1) == 0) {
        GUI::TestSoundSetMessage::GetType::s_guard |= 1;
        GUI::TestSoundSetMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::TestSoundSetMessage::s_classInfo, (unsigned int)h);
}
