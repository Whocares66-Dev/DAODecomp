#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "MessageRegistry.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "GUI/ShowDialogBoxMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared overload lists omit registration methods and receiver bases.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

#include "IGUISystem.h"

Messages::ClassInfo ShowDialogBoxMessage::s_classInfo;
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ShowDialogBoxMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowDialogBoxMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::ShowDialogBoxMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowDialogBoxMessage;
}

// FUNCTION: 0x0060DA90
void GUI::DragonAgeGUISystem::RegisterHandler_ShowDialogBoxMessage()
{
    Handler* h = new Handler;
    if ((ShowDialogBoxMessage::GetType::s_guard & 1) == 0) {
        ShowDialogBoxMessage::GetType::s_guard |= 1;
        ShowDialogBoxMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&ShowDialogBoxMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
