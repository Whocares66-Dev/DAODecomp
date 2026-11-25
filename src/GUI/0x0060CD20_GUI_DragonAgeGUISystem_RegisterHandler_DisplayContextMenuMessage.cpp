#include "Messages/Observer.h"
#include "DisplayContextMenuMessage.h"
#include "Messages/MessageObserver.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
// Retain the receiver inheritance needed here alongside the overload catalogue.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"

#include "GUI/GUISystem.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const DisplayContextMenuMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    DisplayContextMenuMessage, &GUI::DragonAgeGUISystem::HandleMessage> ContextMenuHandler;
__forceinline void InitializeHandler(ContextMenuHandler* p, HandlerFn fp) {
    p->ContextMenuHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<HandlerFn*>(&p->handlerFn) = fp;
}

__forceinline void InitDisplayContextMenuType() {
    if ((DisplayContextMenuMessage::GetType::s_guard & 1) == 0) {
        DisplayContextMenuMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayContextMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
}

// FUNCTION: 0x0060CD20
void GUI::DragonAgeGUISystem::RegisterHandler_DisplayContextMenuMessage()
{
    void* storage = ::operator new(sizeof(ContextMenuHandler));
    ContextMenuHandler* h;
    if (storage) {
        InitializeHandler((ContextMenuHandler*)storage, &GUI::DragonAgeGUISystem::HandleMessage);
        h = (ContextMenuHandler*)storage;
    } else {
        h = 0;
    }
    InitDisplayContextMenuType();
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DisplayContextMenuMessage::s_classInfo, (unsigned int)h);
}
