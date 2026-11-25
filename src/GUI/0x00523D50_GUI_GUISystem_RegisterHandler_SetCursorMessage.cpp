#include "VC8StringOperations.h"
#include <vector>
#include "Messages/Private/MessageHandler.h"
#include "MessageRegistry.h"
#include "GUI/GUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/SetCursorMessage.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

__forceinline Messages::ClassInfo* SetCursorType() {
    if ((GUI::SetCursorMessage::GetType::s_guard & 1) == 0) {
        GUI::SetCursorMessage::GetType::s_guard |= 1;
        GUI::SetCursorMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::SetCursorMessage::s_classInfo;
}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUISystem,
    GUI::SetCursorMessage, &GUI::GUISystem::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUISystem::*Fn)(const GUI::SetCursorMessage&);
    Fn fn = &GUI::GUISystem::HandleMessage_SetCursorMessage;
    *(Fn*)&handlerFn = fn;
}
// FUNCTION: 0x00523D50
void GUI::GUISystem::RegisterHandler_SetCursorMessage() {
    Handler* h = new Handler;
    SetCursorType();
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::SetCursorMessage::s_classInfo, (unsigned int)h);
}






