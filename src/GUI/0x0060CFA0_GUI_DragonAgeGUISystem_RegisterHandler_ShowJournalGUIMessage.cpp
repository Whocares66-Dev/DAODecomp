#include <string.h>
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/ShowJournalGUIMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

inline void* GUI::ShowJournalGUIMessage::GetType() {
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

namespace Messages { namespace Private {
template<>
inline MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowJournalGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage>::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*fn)(const GUI::ShowJournalGUIMessage&) = &GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage;
    memcpy(&handlerFn, &fn, sizeof(fn));
}
}}

// FUNCTION: 0x0060CFA0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowJournalGUIMessage()
{
    MessageRegistry* reg = (MessageRegistry*)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem,
        ShowJournalGUIMessage, &DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage> Handler;
    Handler* h = new Handler;
    reg->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(static_cast<ShowJournalGUIMessage*>(0)->ShowJournalGUIMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}
