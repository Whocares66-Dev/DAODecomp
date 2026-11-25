#include "VC8StringOperations.h"
#include <vector>
#include "Messages/MessageReceiver.h"

// The observer headers carry independent reconstructions of the same base types.
#include "Messages/Observer.h"
#include "GUI/GoToCodexMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "MessageRegistry.h"

#include "IGUISystem.h"

#include "GUI/GUISystem.h"

typedef GUI::DragonAgeGUISystemCallbacks Receiver;
typedef bool (GUI::DragonAgeGUISystem::*CodexCallback)(const GUI::GoToCodexMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver,
    GUI::GoToCodexMessage, &Receiver::HandleMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<CodexCallback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage;
}
}}


// FUNCTION: 0x0060D580
void GUI::DragonAgeGUISystem::RegisterHandler_GoToCodexMessage()
{
    Handler* h = new Handler;
    if ((GoToCodexMessage::GetType::s_guard & 1) == 0) {
        GoToCodexMessage::GetType::s_guard |= 1;
        GoToCodexMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&GoToCodexMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
