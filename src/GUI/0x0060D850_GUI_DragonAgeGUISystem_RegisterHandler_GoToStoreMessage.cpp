// The registry's legacy sender is distinct from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/MessageReceiver.h"
// Observer's minimal vector declaration is independent of the registry vector.
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#include "GUI/GoToStoreMessage.h"
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

namespace GUI {
struct ClassNode { int unk0; void* parent; };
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
            s_guard |= 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
ClassNode GUISystem::s_classInfo;
class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer, public DragonAgeGUISystemCallbacks {
public:
    bool HandleMessage_GoToStoreMessage(const GoToStoreMessage& message);
    void RegisterHandler_GoToStoreMessage();
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode DragonAgeGUISystem::s_classInfo;
}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToStoreMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*callback)(const GUI::GoToStoreMessage&) =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToStoreMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060D850
void GUI::DragonAgeGUISystem::RegisterHandler_GoToStoreMessage()
{
    Handler* h = new Handler;
    if ((GoToStoreMessage::GetType::s_guard & 1) == 0) {
        GoToStoreMessage::GetType::s_guard |= 1;
        GoToStoreMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&GUI::GoToStoreMessage::s_classInfo, (unsigned int)h);
}
