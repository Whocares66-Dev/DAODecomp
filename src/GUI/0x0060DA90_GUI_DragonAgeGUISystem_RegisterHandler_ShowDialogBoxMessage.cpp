// Keep the registry's legacy facade and vector independent of Observer's declarations.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/MessageReceiver.h"
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#include "GUI/ShowDialogBoxMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared overload lists omit registration methods and receiver bases.
#define GUISystem GUISystemHandlerDeclarations
#define DragonAgeGUISystem DragonAgeGUISystemHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef DragonAgeGUISystem
#undef GUISystem
namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class GUISystem {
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

class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer {
public:
    bool HandleMessage_ShowDialogBoxMessage(const ShowDialogBoxMessage& message);
    void RegisterHandler_ShowDialogBoxMessage();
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

Messages::ClassInfo ShowDialogBoxMessage::s_classInfo;
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ShowDialogBoxMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowDialogBoxMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::ShowDialogBoxMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowDialogBoxMessage;
}

// FUNCTION: 0x0060DA90
void GUI::DragonAgeGUISystem::RegisterHandler_ShowDialogBoxMessage()
{
    Handler* h = new Handler;
    if ((ShowDialogBoxMessage::GetType::s_guard & 1) == 0) {
        ShowDialogBoxMessage::GetType::s_guard |= 1;
        ShowDialogBoxMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ShowDialogBoxMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
