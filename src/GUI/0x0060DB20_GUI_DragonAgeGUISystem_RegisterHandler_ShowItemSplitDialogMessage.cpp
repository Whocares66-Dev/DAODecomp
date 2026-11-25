

#include "Messages/Private/MessageHandler.h"
#include "GUI/ShowItemSplitDialogMessage.h"

#include "MessageRegistry.h"

#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "GUI/GUISystem.h"

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ShowItemSplitDialogMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowItemSplitDialogMessage> Handler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowItemSplitDialogMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowItemSplitDialogMessage;
}
}}


// FUNCTION: 0x0060DB20
void GUI::DragonAgeGUISystem::RegisterHandler_ShowItemSplitDialogMessage()
{
    Handler* h = new Handler;

    if ((ShowItemSplitDialogMessage::GetType::s_guard & 1) == 0) {
        ShowItemSplitDialogMessage::GetType::s_guard |= 1;
        ShowItemSplitDialogMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&ShowItemSplitDialogMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

