#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#include "Messages/MessageReceiver.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "GUI/StartDraggingMessage.h"
#include "Messages/Private/MessageHandler.h"
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};
class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
class GUISystem : public GUISystemCallbacks {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
ClassNode GUISystem::s_classInfo;
class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer, public DragonAgeGUISystemCallbacks {
public:
    bool HandleMessage_StartDraggingMessage(const StartDraggingMessage& message);
    void RegisterHandler_StartDraggingMessage();
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode DragonAgeGUISystem::s_classInfo;
Messages::ClassInfo StartDraggingMessage::s_classInfo;
}
__forceinline void* GUI::StartDraggingMessage::GetType() {
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::StartDraggingMessage, &GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::StartDraggingMessage&))&handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage;
}
}}

// FUNCTION: 0x0060F9A0
void GUI::DragonAgeGUISystem::RegisterHandler_StartDraggingMessage()
{
    Handler* h = new Handler();
    ((GUI::StartDraggingMessage*)0)->GUI::StartDraggingMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&GUI::StartDraggingMessage::s_classInfo, (unsigned int)h);
}
