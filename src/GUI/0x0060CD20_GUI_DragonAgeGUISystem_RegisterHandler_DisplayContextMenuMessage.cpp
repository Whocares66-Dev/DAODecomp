// The standalone Observer view has different container declarations.
namespace StandaloneObserver {
#include "Messages/Observer.h"
}
#include "DisplayContextMenuMessage.h"
#define ClassInfo ReceiverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo
// The registry's legacy containers and send facade are independent views.
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
#include "Messages/Private/MessageHandler.h"
// Retain the receiver inheritance needed here alongside the overload catalogue.
#define GUISystem GUISystemHandlerDeclarations
#define DragonAgeGUISystem DragonAgeGUISystemHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef DragonAgeGUISystem
#undef GUISystem

class IGUISystem : public Messages::MessageObserver, public StandaloneObserver::Messages::Observer {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class GUISystem : public IGUISystem {
public:
    static Messages::ReceiverClassInfo s_classInfo;
    __forceinline virtual Messages::ReceiverClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
class DragonAgeGUISystem : public GUISystem {
public:
    static Messages::ReceiverClassInfo s_classInfo;
    __forceinline virtual Messages::ReceiverClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
    bool HandleMessage(const DisplayContextMenuMessage& message);
    void RegisterHandler_DisplayContextMenuMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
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
    void* storage = operator_new(sizeof(ContextMenuHandler));
    ContextMenuHandler* h;
    if (storage) {
        InitializeHandler((ContextMenuHandler*)storage, &GUI::DragonAgeGUISystem::HandleMessage);
        h = (ContextMenuHandler*)storage;
    } else {
        h = 0;
    }
    InitDisplayContextMenuType();
    DragonAgeGUISystem::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&DisplayContextMenuMessage::s_classInfo, (unsigned int)h);
}
