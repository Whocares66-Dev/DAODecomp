#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/MessageObserver.h"
// Observer.h and MessageObserver.h carry independent observer declarations.
#include "Messages/Observer.h"
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver
#include "SelectPreviousCharacterMessage.h"

#include "MessageRegistry.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"

#include "IGUISystem.h"

#include "GUI/GUISystem.h"

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo Messages::GameMessage::s_classInfo;
Messages::ClassInfo SelectPreviousCharacterMessage::s_classInfo;
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    SelectPreviousCharacterMessage, &GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage> PreviousCharacterHandler;
template<> inline PreviousCharacterHandler::MemberFunctionMessageHandler() {}
__forceinline PreviousCharacterHandler* ConstructHandler(PreviousCharacterHandler* h,
    bool (GUI::DragonAgeGUISystem::*callback)(const SelectPreviousCharacterMessage&)) {
    h->PreviousCharacterHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SelectPreviousCharacterMessage&)>(&h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x0060F8F0
void GUI::DragonAgeGUISystem::RegisterHandler_SelectPreviousCharacterMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SelectPreviousCharacterMessage, &GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage> Handler;
    void* memory = ::operator new(sizeof(Handler));
    Handler* h;
    if (memory) {
        h = ConstructHandler(static_cast<Handler*>(memory), &GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage);
    } else {
        h = 0;
    }
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), reinterpret_cast<unsigned int*>(&SelectPreviousCharacterMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
