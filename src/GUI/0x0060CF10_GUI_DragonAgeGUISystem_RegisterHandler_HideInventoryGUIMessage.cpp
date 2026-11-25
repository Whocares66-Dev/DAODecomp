#include <vector>
#include "Messages/MessageReceiver.h"

// The observer headers carry independent reconstructions of the same base types.
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"

#include "GUI/HideInventoryGUIMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "MessageRegistry.h"

namespace SmartData {
class SmartObject : public Messages::MessageObserver {};
}

typedef GUI::DragonAgeGUISystemCallbacks Receiver;
typedef bool (Receiver::*InventoryCallback)(const GUI::HideInventoryGUIMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver,
    GUI::HideInventoryGUIMessage, &Receiver::HandleMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<InventoryCallback*>(&handlerFn) = &Receiver::HandleMessage;
}
}}


// FUNCTION: 0x0060CF10
void GUI::DragonAgeGUISystem::RegisterHandler_HideInventoryGUIMessage()
{
    Handler* h = new Handler;
    if ((HideInventoryGUIMessage::GetType::s_guard & 1) == 0) {
        HideInventoryGUIMessage::GetType::s_guard |= 1;
        HideInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&HideInventoryGUIMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
