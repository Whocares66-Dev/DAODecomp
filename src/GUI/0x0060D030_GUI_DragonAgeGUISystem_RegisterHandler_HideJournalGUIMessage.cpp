#include <string.h>
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/HideJournalGUIMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

inline void* GUI::HideJournalGUIMessage::GetType() {
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

namespace Messages { namespace Private {
template<>
inline MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideJournalGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage>::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*fn)(const GUI::HideJournalGUIMessage&) = &GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage;
    memcpy(&handlerFn, &fn, sizeof(fn));
}
}}

// FUNCTION: 0x0060D030
void GUI::DragonAgeGUISystem::RegisterHandler_HideJournalGUIMessage()
{
    MessageRegistry* reg = (MessageRegistry*)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem,
        HideJournalGUIMessage, &DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage> Handler;
    Handler* h = new Handler;
    reg->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(static_cast<HideJournalGUIMessage*>(0)->HideJournalGUIMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}
