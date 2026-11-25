#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "MessageRegistry.h"
#include "Messages/MessageReceiver.h"
// Observer's minimal vector declaration is independent of the registry vector.
#include "Messages/Observer.h"
#include "GUI/GoToStoreMessage.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace GUI {
struct ClassNode { int unk0; void* parent; };
#include "IGUISystem.h"

}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToStoreMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*callback)(const GUI::GoToStoreMessage&) =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToStoreMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060D850
void GUI::DragonAgeGUISystem::RegisterHandler_GoToStoreMessage()
{
    Handler* h = new Handler;
    if ((GoToStoreMessage::GetType::s_guard & 1) == 0) {
        GoToStoreMessage::GetType::s_guard |= 1;
        GoToStoreMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::GoToStoreMessage::s_classInfo, (unsigned int)h);
}
