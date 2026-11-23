#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "GUI/GoToGuiWithFollowerMessage.h"
#define Messages RegistryMessageSender
#define std RegistryContainers
#include "MessageRegistry.h"
#undef std
#undef Messages
// Import the callback declarations while retaining this receiver's layout.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
struct ClassNode { int unk0; void* parent; };
class GUISystem {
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
class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer {
public:
    bool HandleMessage_GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage& message);
    void RegisterHandler_GoToGuiWithFollowerMessage();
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
    GUI::GoToGuiWithFollowerMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::GoToGuiWithFollowerMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage;
}

// FUNCTION: 0x0060D7C0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToGuiWithFollowerMessage()
{
    Handler* h = new Handler;
    if ((GUI::GoToGuiWithFollowerMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToGuiWithFollowerMessage::GetType::s_guard |= 1;
        GUI::GoToGuiWithFollowerMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&GUI::GoToGuiWithFollowerMessage::s_classInfo, (unsigned int)h);
}
