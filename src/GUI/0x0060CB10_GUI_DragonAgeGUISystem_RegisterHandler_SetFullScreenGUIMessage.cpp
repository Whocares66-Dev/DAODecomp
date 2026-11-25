#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "SetFullScreenGUIMessage.h"
#include "MessageRegistry.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"

#include "IGUISystem.h"

#include "GUI/GUISystem.h"

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo Messages::GameMessage::s_classInfo;
Messages::ClassInfo SetFullScreenGUIMessage::s_classInfo;
unsigned int Messages::GameMessage::GetType::s_guard;
unsigned int SetFullScreenGUIMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    SetFullScreenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage> FullScreenHandler;
template<> inline FullScreenHandler::MemberFunctionMessageHandler() {}
__forceinline FullScreenHandler* ConstructHandler(FullScreenHandler* h,
    bool (GUI::DragonAgeGUISystem::*callback)(const SetFullScreenGUIMessage&)) {
    h->FullScreenHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SetFullScreenGUIMessage&)>(&h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x0060CB10
void GUI::DragonAgeGUISystem::RegisterHandler_SetFullScreenGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetFullScreenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage> Handler;
    void* memory = ::operator new(sizeof(Handler));
    Handler* h;
    if (memory) {
        h = ConstructHandler(static_cast<Handler*>(memory), &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage);
    } else {
        h = 0;
    }
    if ((SetFullScreenGUIMessage::GetType::s_guard & 1) == 0) {
        SetFullScreenGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), reinterpret_cast<unsigned int*>(&SetFullScreenGUIMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
